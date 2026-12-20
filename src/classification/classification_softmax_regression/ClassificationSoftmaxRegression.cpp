#include "src/classification/classification_softmax_regression/ClassificationSoftmaxRegression.h"

#include <cmath>
#include <stdexcept>
#include <utility>


MyVector<double> ClassificationSoftmaxRegression::computeScores(
    const MyVector<double>& input) const {
    MyVector<double> scores(this->countOfClasses);
    for (size_t c = 0; c < this->countOfClasses; c++) {
        const MyVector<double>& classWeights = this->weights[c];
        double score = this->biases[c];
        for (size_t j = 0; j < this->countOfFeatures; j++) {
            score += classWeights[j] * input[j];
        }
        scores.pushBack(score);
    }

    return scores;
}

MyVector<double> ClassificationSoftmaxRegression::computeProbabilities(
    const MyVector<double>& input) const {
    MyVector<double> probabilities = this->computeScores(input);

    double maxScore = probabilities[0];
    for (size_t c = 1; c < this->countOfClasses; c++) {
        if (probabilities[c] > maxScore) {
            maxScore = probabilities[c];
        }
    }

    double sum = 0;
    for (size_t c = 0; c < this->countOfClasses; c++) {
        probabilities[c] = std::exp(probabilities[c] - maxScore);
        sum += probabilities[c];
    }

    for (size_t c = 0; c < this->countOfClasses; c++) {
        probabilities[c] /= sum;
    }

    return probabilities;
}

void ClassificationSoftmaxRegression::shuffle(MyVector<size_t>& indices,
    std::mt19937& generator) const {
    for (size_t i = indices.getSize(); i > 1; i--) {
        const size_t j = generator() % i;
        std::swap(indices[i - 1], indices[j]);
    }
}

ClassificationSoftmaxRegression::ClassificationSoftmaxRegression(
    const double learningRate, const size_t countOfEpochs,
    const size_t batchSize, const double regularization,
    const unsigned int seed) {
    if (learningRate <= 0) {
        throw std::invalid_argument("Learning rate must be greater than zero");
    }

    if (countOfEpochs == 0) {
        throw std::invalid_argument(
            "Count of epochs must be greater than zero");
    }

    if (batchSize == 0) {
        throw std::invalid_argument("Batch size must be greater than zero");
    }

    if (regularization < 0) {
        throw std::invalid_argument("Regularization must be non-negative");
    }

    this->learningRate = learningRate;
    this->countOfEpochs = countOfEpochs;
    this->batchSize = batchSize;
    this->regularization = regularization;
    this->seed = seed;
}

void ClassificationSoftmaxRegression::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    const size_t countOfRows = inputs.getCountOfRows();
    const size_t countOfClasses = this->countClasses(labels);
    const size_t countOfFeatures = inputs.getCountOfCols();

    this->countOfClasses = countOfClasses;
    this->countOfFeatures = countOfFeatures;
    this->weights = MyMatrix<double>(countOfClasses, countOfFeatures);
    this->biases = MyVector<double>(countOfClasses);
    for (size_t c = 0; c < countOfClasses; c++) {
        this->biases.pushBack(0);
    }

    MyMatrix<double> weightGradients(countOfClasses, countOfFeatures);
    MyVector<double> biasGradients = this->biases;

    MyVector<size_t> indices(countOfRows);
    for (size_t i = 0; i < countOfRows; i++) {
        indices.pushBack(i);
    }

    std::mt19937 generator(this->seed);
    for (size_t epoch = 0; epoch < this->countOfEpochs; epoch++) {
        this->shuffle(indices, generator);

        for (size_t start = 0; start < countOfRows; start += this->batchSize) {
            const size_t end = countOfRows - start > this->batchSize
                ? start + this->batchSize
                : countOfRows;

            for (size_t c = 0; c < countOfClasses; c++) {
                biasGradients[c] = 0;
                for (size_t j = 0; j < countOfFeatures; j++) {
                    weightGradients[c][j] = 0;
                }
            }

            for (size_t i = start; i < end; i++) {
                const MyVector<double>& input = inputs[indices[i]];
                const size_t label = labels[indices[i]];
                const MyVector<double> probabilities =
                    this->computeProbabilities(input);

                for (size_t c = 0; c < countOfClasses; c++) {
                    const double error =
                        probabilities[c] - (c == label ? 1.0 : 0.0);
                    biasGradients[c] += error;
                    MyVector<double>& classGradients = weightGradients[c];
                    for (size_t j = 0; j < countOfFeatures; j++) {
                        classGradients[j] += error * input[j];
                    }
                }
            }

            const double countOfBatchRows = (double)(end - start);
            for (size_t c = 0; c < countOfClasses; c++) {
                this->biases[c] -=
                    this->learningRate * biasGradients[c] / countOfBatchRows;

                MyVector<double>& classWeights = this->weights[c];
                const MyVector<double>& classGradients = weightGradients[c];
                for (size_t j = 0; j < countOfFeatures; j++) {
                    const double gradient =
                        classGradients[j] / countOfBatchRows
                        + this->regularization * classWeights[j];
                    classWeights[j] -= this->learningRate * gradient;
                }
            }
        }
    }
}

size_t ClassificationSoftmaxRegression::predict(
    const MyVector<double>& input) const {
    if (this->countOfClasses == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->countOfFeatures) {
        throw std::invalid_argument(
            "Input size does not match count of features");
    }

    const MyVector<double> scores = this->computeScores(input);

    size_t result = 0;
    for (size_t c = 1; c < this->countOfClasses; c++) {
        if (scores[c] > scores[result]) {
            result = c;
        }
    }

    return result;
}

ClassificationType ClassificationSoftmaxRegression::getType() const {
    return ClassificationType::ClassificationSoftmaxRegression;
}

ClassificationBase* ClassificationSoftmaxRegression::clone() const {
    return new ClassificationSoftmaxRegression(*this);
}
