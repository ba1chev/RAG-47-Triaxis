#pragma once

#include <iostream>

#include "src/classification/ClassificationBase.h"
#include "src/classification/ClassificationType.h"


class ClassificationFactoryBase {
public:
    virtual ClassificationBase* create(ClassificationType type,
        std::istream& is) const = 0;
    virtual ~ClassificationFactoryBase() = default;
};
