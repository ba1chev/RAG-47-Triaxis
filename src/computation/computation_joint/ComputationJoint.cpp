#include "src/computation/computation_joint/ComputationJoint.h"

#include <stdexcept>
#include <utility>


ComputationJoint::ComputationJoint(const ClassificationBase& classification) {
    this->classifications.pushBack(classification);
}

MyVector<size_t> ComputationJoint::encode(const MyMatrix<size_t>& labels,
    const MyVector<size_t>& countsOfClasses) const {
    MyVector<size_t> jointLabels(labels.getCountOfRows());
    for (size_t i = 0; i < labels.getCountOfRows(); i++) {
        size_t jointLabel = 0;
        for (size_t k = 0; k < countsOfClasses.getSize(); k++) {
            jointLabel = jointLabel * countsOfClasses[k] + labels(i, k);
        }
        jointLabels.pushBack(jointLabel);
    }

    return jointLabels;
}

MyVector<size_t> ComputationJoint::decode(const size_t jointLabel) const {
    const size_t countOfAxes = this->countsOfClasses.getSize();

    MyVector<size_t> profile(countOfAxes);
    for (size_t k = 0; k < countOfAxes; k++) {
        profile.pushBack(0);
    }

    size_t remaining = jointLabel;
    for (size_t k = countOfAxes; k > 0; k--) {
        profile[k - 1] = remaining % this->countsOfClasses[k - 1];
        remaining /= this->countsOfClasses[k - 1];
    }

    return profile;
}

void ComputationJoint::fit(const MyMatrix<double>& inputs,
    const MyMatrix<size_t>& labels) {
    MyVector<size_t> newCountsOfClasses(labels.getCountOfCols());
    for (size_t k = 0; k < labels.getCountOfCols(); k++) {
        newCountsOfClasses.pushBack(this->countClasses(labels, k));
    }

    MyHeterogeneousVector<ClassificationBase> trained(this->classifications);
    trained[0].train(inputs, this->encode(labels, newCountsOfClasses));

    this->classifications = std::move(trained);
    this->countsOfClasses = std::move(newCountsOfClasses);
}

MyVector<size_t> ComputationJoint::predict(
    const MyVector<double>& input) const {
    if (this->countsOfClasses.isEmpty()) {
        throw std::runtime_error("Model is not trained");
    }

    return this->decode(this->classifications[0].predict(input));
}

size_t ComputationJoint::getCountOfAxes() const {
    return this->countsOfClasses.getSize();
}

ComputationType ComputationJoint::getType() const {
    return ComputationType::ComputationJoint;
}

ComputationBase* ComputationJoint::clone() const {
    return new ComputationJoint(*this);
}
