#include <stdexcept>
#include <utility>

#include "src/computation/computation_independent/ComputationIndependent.h"


ComputationIndependent::ComputationIndependent(
    const MyHeterogeneousVector<ClassificationBase>& classifications) {
    if (classifications.isEmpty()) {
        throw std::invalid_argument(
            "Independent computation needs at least one classification");
    }

    this->classifications = classifications;
}

void ComputationIndependent::fit(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels) {
    if (labels.getCountOfCols() != this->classifications.getSize()) {
        throw std::invalid_argument(
            "Count of classifications must match count of label axes");
    }

    // training one classification per axis on a copy so a failure is safe
    MyHeterogeneousVector<ClassificationBase> trained(this->classifications);
    for (size_t k = 0; k < trained.getSize(); k++) {
        trained[k].train(inputs, labels.getColumn(k));
    }

    this->classifications = std::move(trained);
}

MyVector<size_t> ComputationIndependent::predict(
    const MyVector<double>& input) const {
    MyVector<size_t> profile(this->classifications.getSize());
    // predicting every axis on its own
    for (size_t k = 0; k < this->classifications.getSize(); k++) {
        profile.pushBack(this->classifications[k].predict(input));
    }

    return profile;
}

size_t ComputationIndependent::getCountOfAxes() const {
    return this->classifications.getSize();
}

ComputationType ComputationIndependent::getType() const {
    return ComputationType::ComputationIndependent;
}

ComputationBase* ComputationIndependent::clone() const {
    return new ComputationIndependent(*this);
}
