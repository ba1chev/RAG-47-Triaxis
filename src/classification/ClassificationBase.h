#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationType.h"
#include "src/metric/MetricBase.h"


class ClassificationBase {
protected:
    void validate(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) const;
    size_t countClasses(const MyVector<size_t>& labels) const;
    virtual void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) = 0;

public:
    void train(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels);
    virtual size_t predict(const MyVector<double>& input) const = 0;
    MyVector<size_t> predictAll(const MyMatrix<double>& inputs) const;
    double test(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels, const MetricBase& metric) const;

    virtual ClassificationType getType() const = 0;
    virtual ClassificationBase* clone() const = 0;
    virtual ~ClassificationBase() = default;
};
