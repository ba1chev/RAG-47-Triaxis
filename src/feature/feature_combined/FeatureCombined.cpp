#include <stdexcept>
#include <utility>

#include "src/feature/feature_combined/FeatureCombined.h"


FeatureCombined::FeatureCombined(
    const MyHeterogeneousVector<FeatureBase>& features) {
    if (features.isEmpty()) {
        throw std::invalid_argument(
            "Combined feature must contain at least one feature");
    }

    this->features = features;
}

void FeatureCombined::learn(const MyVector<MyString>& questions) {
    // fitting a copy so the features stay unchanged if one of them throws
    MyHeterogeneousVector<FeatureBase> fitted(this->features);
    for (size_t i = 0; i < fitted.getSize(); i++) {
        fitted[i].fit(questions);
    }

    this->features = std::move(fitted);
}

MyVector<double> FeatureCombined::transform(const MyString& question) const {
    // concatenating the vectors of all features in order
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
