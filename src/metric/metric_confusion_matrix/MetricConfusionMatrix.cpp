#include <stdexcept>
#include <utility>

#include "src/metric/metric_confusion_matrix/MetricConfusionMatrix.h"


MetricConfusionMatrix::MetricConfusionMatrix(
    const MyVector<size_t>& predictions, const MyVector<size_t>& labels) {
    if (labels.isEmpty()) {
        throw std::invalid_argument("Metric data is empty");
    }

    if (predictions.getSize() != labels.getSize()) {
        throw std::invalid_argument(
            "Count of predictions must match count of labels");
    }

    // sizing the matrix by the largest class among labels and predictions
    size_t maxLabel = 0;
    for (size_t i = 0; i < labels.getSize(); i++) {
        if (labels[i] > maxLabel) {
            maxLabel = labels[i];
        }
        if (predictions[i] > maxLabel) {
            maxLabel = predictions[i];
        }
    }
    const size_t countOfClasses = maxLabel + 1;

    // counting with rows as true labels and columns as predictions
    MyMatrix<size_t> counts(countOfClasses, countOfClasses);
    for (size_t i = 0; i < labels.getSize(); i++) {
        counts(labels[i], predictions[i]) += 1;
    }

    this->counts = std::move(counts);
    this->countOfClasses = countOfClasses;
    this->countOfExamples = labels.getSize();
}

const MyVector<size_t>& MetricConfusionMatrix::operator [] (
    const size_t index) const {
    return this->counts[index];
}

size_t MetricConfusionMatrix::getCountOfClasses() const {
    return this->countOfClasses;
}

size_t MetricConfusionMatrix::getCountOfExamples() const {
    return this->countOfExamples;
}

size_t MetricConfusionMatrix::getTruePositives(const size_t label) const {
    // treating classes outside the matrix as never occurring
    if (label >= this->countOfClasses) {
        return 0;
    }

    // taking the true positives from the diagonal
    return this->counts[label][label];
}

size_t MetricConfusionMatrix::getFalsePositives(const size_t label) const {
    if (label >= this->countOfClasses) {
        return 0;
    }

    // summing down the column of the label without the diagonal
    size_t falsePositives = 0;
    for (size_t i = 0; i < this->countOfClasses; i++) {
        if (i != label) {
            falsePositives += this->counts[i][label];
        }
    }

    return falsePositives;
}

size_t MetricConfusionMatrix::getFalseNegatives(const size_t label) const {
    if (label >= this->countOfClasses) {
        return 0;
    }

    // summing along the row of the label without the diagonal
    size_t falseNegatives = 0;
    for (size_t j = 0; j < this->countOfClasses; j++) {
        if (j != label) {
            falseNegatives += this->counts[label][j];
        }
    }

    return falseNegatives;
}

bool MetricConfusionMatrix::isClassPresent(const size_t label) const {
    // treating a class as present if it is a true label or a prediction
    return this->getTruePositives(label) > 0
        || this->getFalsePositives(label) > 0
        || this->getFalseNegatives(label) > 0;
}

std::ostream& operator << (std::ostream& os,
    const MetricConfusionMatrix& confusionMatrix) {
    return os << confusionMatrix.counts;
}
