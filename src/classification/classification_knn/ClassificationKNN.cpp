#include "src/classification/classification_knn/ClassificationKNN.h"

#include <stdexcept>
#include <utility>


double ClassificationKNN::distance(const MyVector<double>& left,
    const MyVector<double>& right) const {
    double sum = 0;
    for (size_t i = 0; i < left.getSize(); i++) {
        const double difference = left[i] - right[i];
        sum += difference * difference;
    }

    return sum;
}

ClassificationKNN::ClassificationKNN(const size_t k) {
    if (k == 0) {
        throw std::invalid_argument("K must be greater than zero");
    }

    this->k = k;
}

void ClassificationKNN::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    this->validate(inputs, labels);

    size_t maxLabel = 0;
    for (size_t i = 0; i < labels.getSize(); i++) {
        if (labels[i] > maxLabel) {
            maxLabel = labels[i];
        }
    }

    this->inputs = inputs;
    this->labels = labels;
    this->countOfClasses = maxLabel + 1;
}

size_t ClassificationKNN::predict(const MyVector<double>& input) const {
    const size_t countOfRows = this->inputs.getCountOfRows();
    if (countOfRows == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->inputs.getCountOfCols()) {
        throw std::invalid_argument(
            "Input size does not match count of features");
    }

    MyVector<double> distances(countOfRows);
    MyVector<size_t> indices(countOfRows);
    for (size_t i = 0; i < countOfRows; i++) {
        distances.pushBack(this->distance(this->inputs[i], input));
        indices.pushBack(i);
    }

    const size_t countOfNeighbours =
        this->k < countOfRows ? this->k : countOfRows;
    for (size_t i = 0; i < countOfNeighbours; i++) {
        size_t nearest = i;
        for (size_t j = i + 1; j < countOfRows; j++) {
            if (distances[j] < distances[nearest]) {
                nearest = j;
            }
        }
        std::swap(distances[i], distances[nearest]);
        std::swap(indices[i], indices[nearest]);
    }

    MyVector<size_t> votes(this->countOfClasses);
    for (size_t i = 0; i < this->countOfClasses; i++) {
        votes.pushBack(0);
    }

    size_t maxVotes = 0;
    for (size_t i = 0; i < countOfNeighbours; i++) {
        const size_t label = this->labels[indices[i]];
        votes[label] += 1;
        if (votes[label] > maxVotes) {
            maxVotes = votes[label];
        }
    }

    size_t result = this->labels[indices[0]];
    for (size_t i = 0; i < countOfNeighbours; i++) {
        const size_t label = this->labels[indices[i]];
        if (votes[label] == maxVotes) {
            result = label;
            break;
        }
    }

    return result;
}

ClassificationType ClassificationKNN::getType() const {
    return ClassificationType::ClassificationKNN;
}

ClassificationBase* ClassificationKNN::clone() const {
    return new ClassificationKNN(*this);
}
