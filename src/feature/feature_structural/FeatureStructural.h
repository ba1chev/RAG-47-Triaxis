#pragma once

#include <cstddef>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/feature/FeatureBase.h"
#include "src/feature/feature_tokenizer/FeatureTokenizer.h"


class FeatureStructural: public FeatureBase {
private:
    FeatureTokenizer tokenizer = FeatureTokenizer(1);
    MyVector<MyString> questionWords;
    MyVector<MyString> auxiliaryWords;
    MyVector<MyString> monthWords;
    MyVector<MyString> relativeTimeWords;
    size_t maxCountOfWords = 0;

    bool contains(const MyVector<MyString>& candidates,
        const MyString& word) const;
    bool containsAny(const MyVector<MyString>& candidates,
        const MyVector<MyString>& words) const;
    bool isNumber(const MyString& word) const;
    bool isYear(const MyString& word) const;
    size_t findQuestionWordIndex(const MyVector<MyString>& words) const;

protected:
    void learn(const MyVector<MyString>& questions) override;

public:
    FeatureStructural();

    MyVector<double> transform(const MyString& question) const override;
    size_t getCountOfFeatures() const override;
    FeatureType getType() const override;
    FeatureBase* clone() const override;
};
