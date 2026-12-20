#include <cctype>
#include <stdexcept>
#include <utility>

#include "src/feature/feature_tokenizer/FeatureTokenizer.h"


FeatureTokenizer::FeatureTokenizer(const size_t maxNGramSize) {
    if (maxNGramSize == 0) {
        throw std::invalid_argument("N-gram size must be greater than zero");
    }

    this->maxNGramSize = maxNGramSize;
}

bool FeatureTokenizer::isTokenSymbol(const char symbol) const {
    const unsigned char code = (unsigned char)symbol;
    // keeping utf-8 bytes so non-ascii letters stay inside words
    return code >= 128 || std::isalnum(code);
}

MyVector<MyString> FeatureTokenizer::splitWords(const MyString& text) const {
    // lowercasing word symbols and replacing every separator with '\0'
    MyString lowered(text);
    for (size_t i = 0; i < lowered.getSize(); i++) {
        if (this->isTokenSymbol(lowered[i])) {
            lowered[i] = (char)std::tolower((unsigned char)lowered[i]);
        }
        else {
            lowered[i] = '\0';
        }
    }

    // constructing each word from its start so it ends at the next '\0'
    MyVector<MyString> words;
    for (size_t i = 0; i < lowered.getSize(); i++) {
        const bool isWordStart =
            lowered[i] != '\0' && (i == 0 || lowered[i - 1] == '\0');
        if (isWordStart) {
            words.pushBack(MyString(lowered.getData() + i));
        }
    }

    return words;
}

MyVector<MyString> FeatureTokenizer::tokenize(const MyString& text) const {
    const MyVector<MyString> words = this->splitWords(text);

    // adding the n-grams of every size after the single words
    MyVector<MyString> tokens(words);
    for (size_t n = 2; n <= this->maxNGramSize; n++) {
        for (size_t i = 0; i + n <= words.getSize(); i++) {
            // joining n consecutive words with spaces
            MyString nGram(words[i]);
            for (size_t k = 1; k < n; k++) {
                nGram += " ";
                nGram += words[i + k];
            }
            tokens.pushBack(std::move(nGram));
        }
    }

    return tokens;
}

size_t FeatureTokenizer::getMaxNGramSize() const {
    return this->maxNGramSize;
}
