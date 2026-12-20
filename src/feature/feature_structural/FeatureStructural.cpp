#include <cctype>
#include <stdexcept>

#include "src/feature/feature_structural/FeatureStructural.h"


FeatureStructural::FeatureStructural() {
    // splitting the word lists with the same tokenizer used for the questions
    this->questionWords = this->tokenizer.splitWords(
        "what who whom whose when where which why how");
    this->auxiliaryWords = this->tokenizer.splitWords(
        "is are was were am do does did can could will would should "
        "has have had shall might must");
    this->monthWords = this->tokenizer.splitWords(
        "january february march april may june july august "
        "september october november december");
    this->relativeTimeWords = this->tokenizer.splitWords(
        "today tonight yesterday tomorrow now current currently latest "
        "recent recently last past ago upcoming next");
}

bool FeatureStructural::contains(const MyVector<MyString>& candidates,
    const MyString& word) const {
    for (size_t i = 0; i < candidates.getSize(); i++) {
        if (candidates[i] == word) {
            return true;
        }
    }

    return false;
}

bool FeatureStructural::containsAny(const MyVector<MyString>& candidates,
    const MyVector<MyString>& words) const {
    for (size_t i = 0; i < words.getSize(); i++) {
        if (this->contains(candidates, words[i])) {
            return true;
        }
    }

    return false;
}

bool FeatureStructural::isNumber(const MyString& word) const {
    for (size_t i = 0; i < word.getSize(); i++) {
        if (!std::isdigit((unsigned char)word[i])) {
            return false;
        }
    }

    // treating an empty word as not a number
    return word.getSize() > 0;
}

bool FeatureStructural::isYear(const MyString& word) const {
    // accepting four-digit numbers starting with 1 or 2 as years
    return this->isNumber(word) && word.getSize() == 4
        && (word[0] == '1' || word[0] == '2');
}

size_t FeatureStructural::findQuestionWordIndex(
    const MyVector<MyString>& words) const {
    const size_t countOfQuestionWords = this->questionWords.getSize();
    // returning the first question word found anywhere in the question
    for (size_t i = 0; i < words.getSize(); i++) {
        for (size_t q = 0; q < countOfQuestionWords; q++) {
            if (words[i] == this->questionWords[q]) {
                return q;
            }
        }
    }

    // using the slot after the question words for yes/no questions
    if (!words.isEmpty() && this->contains(this->auxiliaryWords, words[0])) {
        return countOfQuestionWords;
    }

    // using the last slot for all other questions
    return countOfQuestionWords + 1;
}

void FeatureStructural::learn(const MyVector<MyString>& questions) {
    // finding the longest training question in words
    size_t newMaxCountOfWords = 0;
    for (size_t i = 0; i < questions.getSize(); i++) {
        const size_t countOfWords =
            this->tokenizer.splitWords(questions[i]).getSize();
        if (countOfWords > newMaxCountOfWords) {
            newMaxCountOfWords = countOfWords;
        }
    }

    if (newMaxCountOfWords == 0) {
        throw std::invalid_argument("Questions contain no words");
    }

    this->maxCountOfWords = newMaxCountOfWords;
}

MyVector<double> FeatureStructural::transform(const MyString& question) const {
    if (this->maxCountOfWords == 0) {
        throw std::runtime_error("Feature is not fitted");
    }

    const MyVector<MyString> words = this->tokenizer.splitWords(question);

    // one-hot encoding the question word with yes/no and other slots
    const size_t countOfQuestionWordFeatures = this->questionWords.getSize() + 2;
    const size_t questionWordIndex = this->findQuestionWordIndex(words);
    MyVector<double> result(this->getCountOfFeatures());
    for (size_t q = 0; q < countOfQuestionWordFeatures; q++) {
        result.pushBack(q == questionWordIndex ? 1.0 : 0.0);
    }

    // measuring the length relative to the longest training question
    const double length =
        (double)words.getSize() / (double)this->maxCountOfWords;
    result.pushBack(length < 1 ? length : 1.0);

    // flagging numbers, years, months and relative time words
    bool hasNumber = false;
    bool hasYear = false;
    for (size_t i = 0; i < words.getSize(); i++) {
        hasNumber = hasNumber || this->isNumber(words[i]);
        hasYear = hasYear || this->isYear(words[i]);
    }
    result.pushBack(hasNumber ? 1.0 : 0.0);
    result.pushBack(hasYear ? 1.0 : 0.0);
    result.pushBack(this->containsAny(this->monthWords, words) ? 1.0 : 0.0);
    result.pushBack(
        this->containsAny(this->relativeTimeWords, words) ? 1.0 : 0.0);

    return result;
}

size_t FeatureStructural::getCountOfFeatures() const {
    // counting the question words, yes/no, other, length and four flags
    return this->questionWords.getSize() + 7;
}

FeatureType FeatureStructural::getType() const {
    return FeatureType::FeatureStructural;
}

FeatureBase* FeatureStructural::clone() const {
    return new FeatureStructural(*this);
}
