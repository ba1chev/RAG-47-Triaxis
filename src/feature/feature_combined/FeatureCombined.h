#pragma once

#include <cstddef>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_heterogeneous_vector/MyHeterogeneousVector.hpp"
#include "src/feature/FeatureBase.h"


class FeatureCombined: public FeatureBase {
private:
    MyHeterogeneousVector<FeatureBase> features;

protected:
    void learn(const MyVector<MyString>& questions) override;

public:
    explicit FeatureCombined(
        const MyHeterogeneousVector<FeatureBase>& features);

    MyVector<double> transform(const MyString& question) const override;
    size_t getCountOfFeatures() const override;
    FeatureType getType() const override;
    FeatureBase* clone() const override;
};
