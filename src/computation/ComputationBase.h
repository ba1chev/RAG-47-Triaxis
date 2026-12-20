#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/computation/ComputationType.h"


class ComputationBase {
protected:
    void validate(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels) const;
    size_t countClasses(const MyMatrix<size_t>& labels,
        const size_t axis) const;
    virtual void fit(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels) = 0;

public:
    void train(const MyMatrix<double>& inputs,
        const MyMatrix<size_t>& labels);
    virtual MyVector<size_t> predict(const MyVector<double>& input) const = 0;
    MyMatrix<size_t> predictAll(const MyMatrix<double>& inputs) const;
    virtual size_t getCountOfAxes() const = 0;

    virtual ComputationType getType() const = 0;
    virtual ComputationBase* clone() const = 0;
    virtual ~ComputationBase() = default;
};
