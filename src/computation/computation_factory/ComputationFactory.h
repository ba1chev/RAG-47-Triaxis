#pragma once

#include <cstddef>
#include <iostream>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/classification/ClassificationBase.h"
#include "src/computation/computation_factory/ComputationFactoryBase.h"


class ComputationFactory: public ComputationFactoryBase {
private:
    size_t readSize(std::istream& is) const;
    MyVector<size_t> readOrder(std::istream& is,
        const size_t countOfAxes) const;
    MyHeterogeneousVector<ClassificationBase> readClassifications(
        std::istream& is, const size_t countOfClassifications) const;

public:
    ComputationBase* create(ComputationType type,
        std::istream& is) const override;
};
