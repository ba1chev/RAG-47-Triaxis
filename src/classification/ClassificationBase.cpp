#include "src/classification/ClassificationBase.h"

#include <stdexcept>


void ClassificationBase::validate(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) const {
    if (inputs.getCountOfRows() == 0) {
        throw std::invalid_argument("Classification data is empty");
    }

    if (inputs.getCountOfRows() != labels.getSize()) {
        throw std::invalid_argument(
            "Count of inputs must match count of labels");
    }
}

size_t ClassificationBase::countClasses(const MyVector<size_t>& labels) const {
    size_t maxLabel = 0;
    for (size_t i = 0; i < labels.getSize(); i++) {
        if (labels[i] > maxLabel) {
            maxLabel = labels[i];
        }
    }

    return maxLabel + 1;
}

void ClassificationBase::train(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    this->validate(inputs, labels);
    this->fit(inputs, labels);
}

double ClassificationBase::test(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) const {
    this->validate(inputs, labels);

    size_t correct = 0;
    for (size_t i = 0; i < inputs.getCountOfRows(); i++) {
        if (this->predict(inputs[i]) == labels[i]) {
            correct += 1;
        }
    }

    return (double)correct / (double)inputs.getCountOfRows();
}
