#pragma once

#include <cstddef>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"


class FeatureTokenizer {
private:
    size_t maxNGramSize = 1;

    bool isTokenSymbol(const char symbol) const;

public:
    explicit FeatureTokenizer(const size_t maxNGramSize);

    MyVector<MyString> splitWords(const MyString& text) const;
    MyVector<MyString> tokenize(const MyString& text) const;
    size_t getMaxNGramSize() const;
};
