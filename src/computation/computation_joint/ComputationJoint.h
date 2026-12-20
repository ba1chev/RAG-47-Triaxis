#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/classification/ClassificationBase.h"
#include "src/computation/ComputationBase.h"


class ComputationJoint: public ComputationBase {
private:
    MyHeterogeneousVector<ClassificationBase> classifications;
    MyVector<size_t> countsOfClasses;

    MyVector<size_t> encode(const MyMatrix<size_t>& labels,
        const MyVector<size_t>& countsOfClasses) const;
    MyVector<size_t> decode(const size_t jointLabel) const;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels) override;

public:
    explicit ComputationJoint(const ClassificationBase& classification);

    MyVector<size_t> predict(const MyVector<double>& input) const override;
    size_t getCountOfAxes() const override;
    ComputationType getType() const override;
    ComputationBase* clone() const override;
};
