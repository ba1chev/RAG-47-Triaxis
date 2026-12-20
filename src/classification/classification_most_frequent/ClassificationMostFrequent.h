#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationBase.h"


class ClassificationMostFrequent: public ClassificationBase {
private:
    size_t countOfClasses = 0;
    size_t countOfFeatures = 0;
    size_t mostFrequentLabel = 0;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) override;

public:
    size_t predict(const MyVector<double>& input) const override;
    ClassificationType getType() const override;
    ClassificationBase* clone() const override;
};
