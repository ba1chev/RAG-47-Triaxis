#include <stdexcept>

#include "src/computation/computation_factory/ComputationFactory.h"
#include "src/computation/computation_independent/ComputationIndependent.h"
#include "src/computation/computation_joint/ComputationJoint.h"
#include "src/computation/computation_chain/ComputationChain.h"
#include "src/classification/classification_factory/ClassificationFactory.h"


size_t ComputationFactory::readSize(std::istream& is) const {
    // reading a signed value so negative sizes are rejected
    long long value = 0;
    is >> value;
    if (!is || value < 0) {
        throw std::runtime_error("Invalid computation input");
    }

    return (size_t)value;
}

MyVector<size_t> ComputationFactory::readOrder(std::istream& is,
    const size_t countOfAxes) const {
    MyVector<size_t> order;
    for (size_t k = 0; k < countOfAxes; k++) {
        order.pushBack(this->readSize(is));
    }

    return order;
}

MyHeterogeneousVector<ClassificationBase>
ComputationFactory::readClassifications(std::istream& is,
    const size_t countOfClassifications) const {
    const ClassificationFactory classificationFactory;

    MyHeterogeneousVector<ClassificationBase> classifications;
    for (size_t i = 0; i < countOfClassifications; i++) {
        // reading the type of every classification before its parameters
        int classificationTypeInt = 0;
        is >> classificationTypeInt;
        if (!is) {
            throw std::runtime_error("Invalid computation input");
        }

        const ClassificationType classificationType =
            (ClassificationType)classificationTypeInt;
        classifications.pushBack(
            classificationFactory.create(classificationType, is));
    }

    return classifications;
}

ComputationBase* ComputationFactory::create(ComputationType type,
    std::istream& is) const {
    switch (type) {
        case ComputationType::ComputationIndependent: {
            // reading the count of axes and one classification per axis
            const size_t countOfAxes = this->readSize(is);
            const MyHeterogeneousVector<ClassificationBase> classifications =
                this->readClassifications(is, countOfAxes);

            return new ComputationIndependent(classifications);
        }
        case ComputationType::ComputationJoint: {
            // reading the single classification for the joint labels
            const MyHeterogeneousVector<ClassificationBase> classifications =
                this->readClassifications(is, 1);

            return new ComputationJoint(classifications[0]);
        }
        case ComputationType::ComputationChain: {
            // reading the count of axes, the order and the classifications
            const size_t countOfAxes = this->readSize(is);
            const MyVector<size_t> order = this->readOrder(is, countOfAxes);
            const MyHeterogeneousVector<ClassificationBase> classifications =
                this->readClassifications(is, countOfAxes);

            return new ComputationChain(classifications, order);
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
