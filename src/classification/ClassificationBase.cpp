#include <stdexcept>

#include "src/classification/ClassificationBase.h"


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
    // counting classes as the largest label plus one since labels start at zero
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

MyVector<size_t> ClassificationBase::predictAll(
    const MyMatrix<double>& inputs) const {
    MyVector<size_t> predictions(inputs.getCountOfRows());
    for (size_t i = 0; i < inputs.getCountOfRows(); i++) {
        predictions.pushBack(this->predict(inputs[i]));
    }

    return predictions;
}

double ClassificationBase::test(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels, const MetricBase& metric) const {
    this->validate(inputs, labels);
    return metric.compute(this->predictAll(inputs), labels);
}
