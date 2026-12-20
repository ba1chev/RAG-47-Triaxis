#include <stdexcept>
#include <utility>

#include "src/computation/computation_chain/ComputationChain.h"


ComputationChain::ComputationChain(
    const MyHeterogeneousVector<ClassificationBase>& classifications,
    const MyVector<size_t>& order) {
    if (classifications.isEmpty()) {
        throw std::invalid_argument(
            "Chain computation needs at least one classification");
    }

    this->validateOrder(order, classifications.getSize());
    this->classifications = classifications;
    this->order = order;
}

void ComputationChain::validateOrder(const MyVector<size_t>& order,
    const size_t countOfAxes) const {
    if (order.getSize() != countOfAxes) {
        throw std::invalid_argument(
            "Chain order must contain every axis exactly once");
    }

    // marking every axis as unused
    MyVector<bool> isUsed(countOfAxes);
    for (size_t k = 0; k < countOfAxes; k++) {
        isUsed.pushBack(false);
    }

    // rejecting axes out of range and axes that appear twice
    for (size_t k = 0; k < order.getSize(); k++) {
        if (order[k] >= countOfAxes || isUsed[order[k]]) {
            throw std::invalid_argument(
                "Chain order must contain every axis exactly once");
        }
        isUsed[order[k]] = true;
    }
}

MyVector<double> ComputationChain::extend(const MyVector<double>& input,
    const MyVector<size_t>& profile, const size_t step,
    const MyVector<size_t>& countsOfClasses) const {
    MyVector<double> extended(input);
    // appending a one-hot block for every previous axis in chain order
    for (size_t j = 0; j < step; j++) {
        const size_t axis = this->order[j];
        for (size_t c = 0; c < countsOfClasses[axis]; c++) {
            extended.pushBack(profile[axis] == c ? 1.0 : 0.0);
        }
    }

    return extended;
}

MyMatrix<double> ComputationChain::extendAll(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels, const size_t step,
    const MyVector<size_t>& countsOfClasses) const {
    MyMatrix<double> extended;
    for (size_t i = 0; i < inputs.getCountOfRows(); i++) {
        const MyVector<double> row =
            this->extend(inputs[i], labels[i], step, countsOfClasses);
        // sizing the matrix by the first row since the width depends on step
        if (i == 0) {
            extended = MyMatrix<double>(inputs.getCountOfRows(), row.getSize());
        }

        for (size_t j = 0; j < row.getSize(); j++) {
            extended(i, j) = row[j];
        }
    }

    return extended;
}

void ComputationChain::fit(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels) {
    if (labels.getCountOfCols() != this->classifications.getSize()) {
        throw std::invalid_argument(
            "Count of classifications must match count of label axes");
    }

    // counting the classes of every axis for the one-hot blocks
    MyVector<size_t> newCountsOfClasses(labels.getCountOfCols());
    for (size_t k = 0; k < labels.getCountOfCols(); k++) {
        newCountsOfClasses.pushBack(this->countClasses(labels, k));
    }

    // training a copy so a failure keeps the old models
    MyHeterogeneousVector<ClassificationBase> trained(this->classifications);
    // using the true labels of the previous axes while training
    for (size_t step = 0; step < trained.getSize(); step++) {
        trained[step].train(
            this->extendAll(inputs, labels, step, newCountsOfClasses),
            labels.getColumn(this->order[step]));
    }

    this->classifications = std::move(trained);
    this->countsOfClasses = std::move(newCountsOfClasses);
}

MyVector<size_t> ComputationChain::predict(
    const MyVector<double>& input) const {
    if (this->countsOfClasses.isEmpty()) {
        throw std::runtime_error("Model is not trained");
    }

    // filling the profile in chain order
    const size_t countOfAxes = this->classifications.getSize();
    MyVector<size_t> profile(countOfAxes);
    for (size_t k = 0; k < countOfAxes; k++) {
        profile.pushBack(0);
    }

    // using the predicted labels of the previous axes while predicting
    for (size_t step = 0; step < countOfAxes; step++) {
        profile[this->order[step]] = this->classifications[step].predict(
            this->extend(input, profile, step, this->countsOfClasses));
    }

    return profile;
}

size_t ComputationChain::getCountOfAxes() const {
    return this->classifications.getSize();
}

ComputationType ComputationChain::getType() const {
    return ComputationType::ComputationChain;
}

ComputationBase* ComputationChain::clone() const {
    return new ComputationChain(*this);
}
