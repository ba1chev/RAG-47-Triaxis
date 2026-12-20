#include <cmath>
#include <stdexcept>
#include <utility>

#include "src/classification/classification_naive_bayes/ClassificationNaiveBayes.h"


void ClassificationNaiveBayes::validateWordCounts(
    const MyVector<double>& wordCounts) const {
    for (size_t j = 0; j < wordCounts.getSize(); j++) {
        if (wordCounts[j] < 0) {
            throw std::invalid_argument("Word counts must be non-negative");
        }
    }
}

MyVector<size_t> ClassificationNaiveBayes::countMessages(
    const MyVector<size_t>& labels, const size_t countOfClasses) const {
    MyVector<size_t> countOfMessages(countOfClasses);
    for (size_t c = 0; c < countOfClasses; c++) {
        countOfMessages.pushBack(0);
    }

    for (size_t i = 0; i < labels.getSize(); i++) {
        countOfMessages[labels[i]] += 1;
    }

    return countOfMessages;
}

MyMatrix<double> ClassificationNaiveBayes::countWords(
    const MyMatrix<double>& inputs, const MyVector<size_t>& labels,
    const size_t countOfClasses) const {
    MyMatrix<double> wordCounts(countOfClasses, inputs.getCountOfCols());
    // summing the word counts of all messages in each class
    for (size_t i = 0; i < inputs.getCountOfRows(); i++) {
        const size_t label = labels[i];
        for (size_t j = 0; j < inputs.getCountOfCols(); j++) {
            wordCounts(label, j) += inputs(i, j);
        }
    }

    return wordCounts;
}

MyVector<double> ClassificationNaiveBayes::computePriors(
    const MyVector<size_t>& countOfMessages,
    const size_t countOfAllMessages) const {
    MyVector<double> priors(countOfMessages.getSize());
    // estimating each prior as the share of messages in that class
    for (size_t c = 0; c < countOfMessages.getSize(); c++) {
        priors.pushBack(
            (double)countOfMessages[c] / (double)countOfAllMessages);
    }

    return priors;
}

MyMatrix<double> ClassificationNaiveBayes::computeLikelihoods(
    const MyMatrix<double>& wordCounts) const {
    const size_t countOfClasses = wordCounts.getCountOfRows();
    const size_t countOfWords = wordCounts.getCountOfCols();

    MyMatrix<double> likelihoods(countOfClasses, countOfWords);
    for (size_t c = 0; c < countOfClasses; c++) {
        double countOfAllWords = 0;
        for (size_t j = 0; j < countOfWords; j++) {
            countOfAllWords += wordCounts[c][j];
        }

        // smoothing with alpha so unseen words keep a non-zero likelihood
        const double denominator =
            countOfAllWords + this->alpha * (double)countOfWords;
        for (size_t j = 0; j < countOfWords; j++) {
            likelihoods(c, j) = (wordCounts(c, j) + this->alpha) / denominator;
        }
    }

    return likelihoods;
}

ClassificationNaiveBayes::ClassificationNaiveBayes(const double alpha) {
    if (alpha <= 0) {
        throw std::invalid_argument("Alpha must be greater than zero");
    }

    this->alpha = alpha;
}

void ClassificationNaiveBayes::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    const size_t countOfRows = inputs.getCountOfRows();
    for (size_t i = 0; i < countOfRows; i++) {
        this->validateWordCounts(inputs[i]);
    }

    const size_t countOfClasses = this->countClasses(labels);

    const MyVector<size_t> countOfMessages =
        this->countMessages(labels, countOfClasses);
    const MyMatrix<double> wordCounts =
        this->countWords(inputs, labels, countOfClasses);

    MyVector<double> priors =
        this->computePriors(countOfMessages, countOfRows);
    MyMatrix<double> likelihoods = this->computeLikelihoods(wordCounts);

    this->countOfClasses = countOfClasses;
    this->countOfWords = inputs.getCountOfCols();
    this->priors = std::move(priors);
    this->likelihoods = std::move(likelihoods);
}

size_t ClassificationNaiveBayes::predict(const MyVector<double>& input) const {
    if (this->countOfClasses == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->countOfWords) {
        throw std::invalid_argument(
            "Input size does not match count of words");
    }

    this->validateWordCounts(input);

    bool hasResult = false;
    size_t result = 0;
    double bestScore = 0;

    for (size_t c = 0; c < this->countOfClasses; c++) {
        // skipping classes without training messages since log(0) is undefined
        if (this->priors[c] == 0) {
            continue;
        }

        // summing logs instead of multiplying so the score does not underflow
        double score = std::log(this->priors[c]);
        for (size_t j = 0; j < this->countOfWords; j++) {
            score += input[j] * std::log(this->likelihoods[c][j]);
        }

        if (!hasResult || score > bestScore) {
            hasResult = true;
            result = c;
            bestScore = score;
        }
    }

    return result;
}

ClassificationType ClassificationNaiveBayes::getType() const {
    return ClassificationType::ClassificationNaiveBayes;
}

ClassificationBase* ClassificationNaiveBayes::clone() const {
    return new ClassificationNaiveBayes(*this);
}
