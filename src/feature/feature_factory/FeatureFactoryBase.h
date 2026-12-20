#pragma once

#include <iostream>

#include "src/feature/FeatureBase.h"
#include "src/feature/FeatureType.h"


class FeatureFactoryBase {
public:
    virtual FeatureBase* create(FeatureType type, std::istream& is) const = 0;
    virtual ~FeatureFactoryBase() = default;
};
