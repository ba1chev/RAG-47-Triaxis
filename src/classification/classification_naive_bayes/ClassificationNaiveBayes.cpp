#include "src/classification/classification_naive_bayes/ClassificationNaiveBayes.h"

#include <cmath>
#include <stdexcept>
#include <utility>


void ClassificationNaiveBayes::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    this->validate(inputs, labels);

    const size_t countOfRows = inputs.getCountOfRows();
    const size_t countOfFeatures = inputs.getCountOfCols();

    size_t maxLabel = 0;
    for (size_t i = 0; i < countOfRows; i++) {
        if (labels[i] > maxLabel) {
            maxLabel = labels[i];
        }
    }
    const size_t countOfClasses = maxLabel + 1;

    MyVector<size_t> classCounts(countOfClasses);
    for (size_t c = 0; c < countOfClasses; c++) {
        classCounts.pushBack(0);
    }

    MyMatrix<double> means(countOfClasses, countOfFeatures);
    for (size_t i = 0; i < countOfRows; i++) {
        const size_t label = labels[i];
        classCounts[label] += 1;
        for (size_t j = 0; j < countOfFeatures; j++) {
            means[label][j] += inputs[i][j];
        }
    }

    for (size_t c = 0; c < countOfClasses; c++) {
        if (classCounts[c] == 0) {
            continue;
        }
        for (size_t j = 0; j < countOfFeatures; j++) {
            means[c][j] /= (double)classCounts[c];
        }
    }

    MyMatrix<double> variances(countOfClasses, countOfFeatures);
    for (size_t i = 0; i < countOfRows; i++) {
        const size_t label = labels[i];
        for (size_t j = 0; j < countOfFeatures; j++) {
            const double difference = inputs[i][j] - means[label][j];
            variances[label][j] += difference * difference;
        }
    }

    const double epsilon = 1e-9;
    for (size_t c = 0; c < countOfClasses; c++) {
        for (size_t j = 0; j < countOfFeatures; j++) {
            if (classCounts[c] > 0) {
                variances[c][j] /= (double)classCounts[c];
            }
            variances[c][j] += epsilon;
        }
    }

    MyVector<double> priors(countOfClasses);
    for (size_t c = 0; c < countOfClasses; c++) {
        priors.pushBack((double)classCounts[c] / (double)countOfRows);
    }

    this->countOfClasses = countOfClasses;
    this->countOfFeatures = countOfFeatures;
    this->classCounts = std::move(classCounts);
    this->priors = std::move(priors);
    this->means = std::move(means);
    this->variances = std::move(variances);
}

size_t ClassificationNaiveBayes::predict(const MyVector<double>& input) const {
    if (this->countOfClasses == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->countOfFeatures) {
        throw std::invalid_argument(
            "Input size does not match count of features");
    }

    const double pi = std::acos(-1.0);
    bool hasResult = false;
    size_t result = 0;
    double bestScore = 0;

    for (size_t c = 0; c < this->countOfClasses; c++) {
        if (this->classCounts[c] == 0) {
            continue;
        }

        double score = std::log(this->priors[c]);
        for (size_t j = 0; j < this->countOfFeatures; j++) {
            const double variance = this->variances[c][j];
            const double difference = input[j] - this->means[c][j];
            score -= 0.5 * std::log(2 * pi * variance);
            score -= difference * difference / (2 * variance);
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
