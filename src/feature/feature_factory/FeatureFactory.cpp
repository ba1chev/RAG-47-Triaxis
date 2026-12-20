#include <stdexcept>

#include "src/feature/feature_factory/FeatureFactory.h"
#include "src/feature/feature_tf_idf/FeatureTfIdf.h"
#include "src/feature/feature_structural/FeatureStructural.h"
#include "src/feature/feature_combined/FeatureCombined.h"


size_t FeatureFactory::readSize(std::istream& is) const {
    // reading as signed so negative input is rejected instead of wrapping
    long long value = 0;
    is >> value;
    if (!is || value < 0) {
        throw std::runtime_error("Invalid feature input");
    }

    return (size_t)value;
}

FeatureType FeatureFactory::readType(std::istream& is) const {
    int typeInt = 0;
    is >> typeInt;
    if (!is) {
        throw std::runtime_error("Invalid feature input");
    }

    return (FeatureType)typeInt;
}

MyHeterogeneousVector<FeatureBase> FeatureFactory::readFeatures(
    std::istream& is) const {
    // reading the count followed by a type and description for every feature
    const size_t countOfFeatures = this->readSize(is);

    MyHeterogeneousVector<FeatureBase> features;
    for (size_t i = 0; i < countOfFeatures; i++) {
        const FeatureType type = this->readType(is);
        features.pushBack(this->create(type, is));
    }

    return features;
}

FeatureBase* FeatureFactory::create(FeatureType type, std::istream& is) const {
    switch (type) {
        case FeatureType::FeatureTfIdf: {
            const size_t maxNGramSize = this->readSize(is);
            const size_t minDocumentFrequency = this->readSize(is);

            return new FeatureTfIdf(maxNGramSize, minDocumentFrequency);
        }
        case FeatureType::FeatureStructural: {
            return new FeatureStructural();
        }
        case FeatureType::FeatureCombined: {
            // reading the nested feature descriptions recursively
            const MyHeterogeneousVector<FeatureBase> features =
                this->readFeatures(is);

            return new FeatureCombined(features);
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
