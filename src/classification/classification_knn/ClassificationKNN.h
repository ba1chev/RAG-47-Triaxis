#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationBase.h"
#include "src/classification/classification_knn/classification_knn_distance/ClassificationKNNDistance.h"


class ClassificationKNN: public ClassificationBase {
private:
    size_t k = 0;
    ClassificationKNNDistance distance = nullptr;
    size_t countOfClasses = 0;
    MyMatrix<double> inputs;
    MyVector<size_t> labels;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) override;

public:
    ClassificationKNN(const size_t k, ClassificationKNNDistance distance);

    size_t predict(const MyVector<double>& input) const override;
    ClassificationType getType() const override;
    ClassificationBase* clone() const override;
};
