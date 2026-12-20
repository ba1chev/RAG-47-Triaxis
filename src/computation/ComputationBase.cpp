#include <stdexcept>

#include "src/computation/ComputationBase.h"


void ComputationBase::validate(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels) const {
    if (inputs.getCountOfRows() == 0) {
        throw std::invalid_argument("Computation data is empty");
    }

    if (inputs.getCountOfRows() != labels.getCountOfRows()) {
        throw std::invalid_argument(
            "Count of inputs must match count of labels");
    }
}

size_t ComputationBase::countClasses(const MyMatrix<size_t>& labels,
    const size_t axis) const {
    // labels start from zero so the count is the largest label plus one
    size_t maxLabel = 0;
    for (size_t i = 0; i < labels.getCountOfRows(); i++) {
        if (labels(i, axis) > maxLabel) {
            maxLabel = labels(i, axis);
        }
    }

    return maxLabel + 1;
}

void ComputationBase::train(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels) {
    this->validate(inputs, labels);
    this->fit(inputs, labels);
}

MyMatrix<size_t> ComputationBase::predictAll(
    const MyMatrix<double>& inputs) const {
    MyMatrix<size_t> predictions(inputs.getCountOfRows(),
        this->getCountOfAxes());
    // predicting the profile of every row as one row of the matrix
    for (size_t i = 0; i < inputs.getCountOfRows(); i++) {
        const MyVector<size_t> profile = this->predict(inputs[i]);
        for (size_t k = 0; k < profile.getSize(); k++) {
            predictions(i, k) = profile[k];
        }
    }

    return predictions;
}
