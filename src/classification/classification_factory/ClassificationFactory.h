#pragma once

#include <cstddef>
#include <iostream>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/classification/classification_factory/ClassificationFactoryBase.h"
#include "src/classification/classification_knn/classification_knn_distance/ClassificationKNNDistance.h"


class ClassificationFactory: public ClassificationFactoryBase {
private:
    size_t readSize(std::istream& is) const;
    double readDouble(std::istream& is) const;
    ClassificationKNNDistance readDistance(std::istream& is) const;
    MyVector<size_t> readHiddenLayerSizes(std::istream& is) const;

public:
    ClassificationBase* create(ClassificationType type,
        std::istream& is) const override;
};
