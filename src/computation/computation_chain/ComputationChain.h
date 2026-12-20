#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/classification/ClassificationBase.h"
#include "src/computation/ComputationBase.h"


class ComputationChain: public ComputationBase {
private:
    MyHeterogeneousVector<ClassificationBase> classifications;
    MyVector<size_t> order;
    MyVector<size_t> countsOfClasses;

    void validateOrder(const MyVector<size_t>& order,
        const size_t countOfAxes) const;
    MyVector<double> extend(const MyVector<double>& input,
        const MyVector<size_t>& profile, const size_t step,
        const MyVector<size_t>& countsOfClasses) const;
    MyMatrix<double> extendAll(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels, const size_t step,
        const MyVector<size_t>& countsOfClasses) const;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels) override;

public:
    ComputationChain(
        const MyHeterogeneousVector<ClassificationBase>& classifications,
        const MyVector<size_t>& order);

    MyVector<size_t> predict(const MyVector<double>& input) const override;
    size_t getCountOfAxes() const override;
    ComputationType getType() const override;
    ComputationBase* clone() const override;
};
