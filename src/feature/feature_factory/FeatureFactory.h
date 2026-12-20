#pragma once

#include <cstddef>
#include <iostream>

#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/feature/feature_factory/FeatureFactoryBase.h"


class FeatureFactory: public FeatureFactoryBase {
private:
    size_t readSize(std::istream& is) const;
    FeatureType readType(std::istream& is) const;
    MyHeterogeneousVector<FeatureBase> readFeatures(std::istream& is) const;

public:
    FeatureBase* create(FeatureType type, std::istream& is) const override;
};
