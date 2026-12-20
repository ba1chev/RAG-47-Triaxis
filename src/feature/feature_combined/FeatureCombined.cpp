#include "src/feature/feature_combined/FeatureCombined.h"

#include <stdexcept>
#include <utility>


FeatureCombined::FeatureCombined(
    const MyHeterogeneousVector<FeatureBase>& features) {
    if (features.isEmpty()) {
        throw std::invalid_argument(
            "Combined feature must contain at least one feature");
    }

    this->features = features;
}

void FeatureCombined::learn(const MyVector<MyString>& questions) {
    MyHeterogeneousVector<FeatureBase> fitted(this->features);
    for (size_t i = 0; i < fitted.getSize(); i++) {
        fitted[i].fit(questions);
    }

    this->features = std::move(fitted);
}

MyVector<double> FeatureCombined::transform(const MyString& question) const {
    MyVector<double> result(this->getCountOfFeatures());
    for (size_t i = 0; i < this->features.getSize(); i++) {
        const MyVector<double> part = this->features[i].transform(question);
        for (size_t j = 0; j < part.getSize(); j++) {
            result.pushBack(part[j]);
        }
    }

    return result;
}

size_t FeatureCombined::getCountOfFeatures() const {
    size_t countOfFeatures = 0;
    for (size_t i = 0; i < this->features.getSize(); i++) {
        countOfFeatures += this->features[i].getCountOfFeatures();
    }

    return countOfFeatures;
}

FeatureType FeatureCombined::getType() const {
    return FeatureType::FeatureCombined;
}

FeatureBase* FeatureCombined::clone() const {
    return new FeatureCombined(*this);
}
