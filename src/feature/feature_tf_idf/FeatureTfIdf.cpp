#include <cmath>
#include <stdexcept>
#include <utility>

#include "src/feature/feature_tf_idf/FeatureTfIdf.h"


FeatureTfIdf::FeatureTfIdf(const size_t maxNGramSize,
    const size_t minDocumentFrequency): tokenizer(maxNGramSize) {
    if (minDocumentFrequency == 0) {
        throw std::invalid_argument(
            "Minimum document frequency must be greater than zero");
    }

    this->minDocumentFrequency = minDocumentFrequency;
}

void FeatureTfIdf::learn(const MyVector<MyString>& questions) {
    // counting the document frequency of every term
    MyHashMap<MyString, size_t> documentFrequencies;
    MyVector<MyString> terms;
    for (size_t i = 0; i < questions.getSize(); i++) {
        const MyVector<MyString> tokens = this->tokenizer.tokenize(questions[i]);

        // counting each term once per question for the document frequency
        MyHashMap<MyString, bool> seen;
        for (size_t j = 0; j < tokens.getSize(); j++) {
            if (seen.contains(tokens[j])) {
                continue;
            }
            seen[tokens[j]] = true;

            // remembering the terms in order of first appearance
            if (!documentFrequencies.contains(tokens[j])) {
                terms.pushBack(tokens[j]);
            }
            documentFrequencies[tokens[j]] += 1;
        }
    }

    // building the vocabulary from the terms that appear in enough questions
    const double countOfQuestions = (double)questions.getSize();
    MyHashMap<MyString, size_t> newVocabulary;
    MyVector<double> newInverseDocumentFrequencies;
    for (size_t i = 0; i < terms.getSize(); i++) {
        const size_t documentFrequency = documentFrequencies[terms[i]];
        if (documentFrequency < this->minDocumentFrequency) {
            continue;
        }

        // using the smoothed idf ln((1 + n) / (1 + df)) + 1
        newVocabulary[terms[i]] = newInverseDocumentFrequencies.getSize();
        newInverseDocumentFrequencies.pushBack(
            std::log((1 + countOfQuestions) / (1 + (double)documentFrequency))
            + 1);
    }

    if (newInverseDocumentFrequencies.isEmpty()) {
        throw std::invalid_argument("Vocabulary is empty");
    }

    // replacing the state only after the whole vocabulary is built
    this->vocabulary = std::move(newVocabulary);
    this->inverseDocumentFrequencies = std::move(newInverseDocumentFrequencies);
}

MyVector<double> FeatureTfIdf::transform(const MyString& question) const {
    const size_t countOfFeatures = this->inverseDocumentFrequencies.getSize();
    if (countOfFeatures == 0) {
        throw std::runtime_error("Feature is not fitted");
    }

    MyVector<double> result(countOfFeatures);
    for (size_t j = 0; j < countOfFeatures; j++) {
        result.pushBack(0);
    }

    // counting the term frequencies of the known terms
    const MyVector<MyString> tokens = this->tokenizer.tokenize(question);
    for (size_t i = 0; i < tokens.getSize(); i++) {
        if (this->vocabulary.contains(tokens[i])) {
            result[this->vocabulary[tokens[i]]] += 1;
        }
    }

    // weighting by idf and accumulating the squared norm
    double squaredNorm = 0;
    for (size_t j = 0; j < countOfFeatures; j++) {
        result[j] *= this->inverseDocumentFrequencies[j];
        squaredNorm += result[j] * result[j];
    }

    // normalizing to unit length unless no known term was found
    if (squaredNorm > 0) {
        const double norm = std::sqrt(squaredNorm);
        for (size_t j = 0; j < countOfFeatures; j++) {
            result[j] /= norm;
        }
    }

    return result;
}

size_t FeatureTfIdf::getCountOfFeatures() const {
    return this->inverseDocumentFrequencies.getSize();
}

FeatureType FeatureTfIdf::getType() const {
    return FeatureType::FeatureTfIdf;
}

FeatureBase* FeatureTfIdf::clone() const {
    return new FeatureTfIdf(*this);
}
