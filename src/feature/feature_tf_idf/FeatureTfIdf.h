#pragma once

#include <cstddef>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_hash_map/MyHashMap.hpp"
#include "src/feature/FeatureBase.h"
#include "src/feature/feature_tokenizer/FeatureTokenizer.h"


class FeatureTfIdf: public FeatureBase {
private:
    FeatureTokenizer tokenizer = FeatureTokenizer(1);
    size_t minDocumentFrequency = 1;
    MyHashMap<MyString, size_t> vocabulary;
    MyVector<double> inverseDocumentFrequencies;

protected:
    void learn(const MyVector<MyString>& questions) override;

public:
    FeatureTfIdf(const size_t maxNGramSize,
        const size_t minDocumentFrequency);

    MyVector<double> transform(const MyString& question) const override;
    size_t getCountOfFeatures() const override;
    FeatureType getType() const override;
    FeatureBase* clone() const override;
};
