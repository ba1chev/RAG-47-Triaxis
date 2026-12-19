#pragma once

#include <cstddef>
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationBase.h"


class ClassificationKNN: public ClassificationBase {
private:
    size_t k = 0;
    size_t countOfClasses = 0;
    MyMatrix<double> inputs;
    MyVector<size_t> labels;

    double distance(const MyVector<double>& left,
        const MyVector<double>& right) const;

public:
    ClassificationKNN(const size_t k);

    void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) override;
    size_t predict(const MyVector<double>& input) const override;
    ClassificationType getType() const override;
    ClassificationBase* clone() const override;
};
