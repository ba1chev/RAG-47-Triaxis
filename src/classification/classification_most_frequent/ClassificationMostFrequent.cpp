#include <stdexcept>

#include "src/classification/classification_most_frequent/ClassificationMostFrequent.h"


void ClassificationMostFrequent::fit(const MyMatrix<double>& inputs,
    const MyVector<size_t>& labels) {
    const size_t countOfClasses = this->countClasses(labels);

    MyVector<size_t> countOfLabels(countOfClasses);
    for (size_t c = 0; c < countOfClasses; c++) {
        countOfLabels.pushBack(0);
    }

    // counting how many times each label appears
    for (size_t i = 0; i < labels.getSize(); i++) {
        countOfLabels[labels[i]] += 1;
    }

    // picking the most frequent label, the lowest one on ties
    size_t mostFrequentLabel = 0;
    for (size_t c = 1; c < countOfClasses; c++) {
        if (countOfLabels[c] > countOfLabels[mostFrequentLabel]) {
            mostFrequentLabel = c;
        }
    }

    this->countOfClasses = countOfClasses;
    this->countOfFeatures = inputs.getCountOfCols();
    this->mostFrequentLabel = mostFrequentLabel;
}

size_t ClassificationMostFrequent::predict(
    const MyVector<double>& input) const {
    if (this->countOfClasses == 0) {
        throw std::runtime_error("Model is not trained");
    }

    if (input.getSize() != this->countOfFeatures) {
        throw std::invalid_argument(
            "Input size does not match count of features");
    }

    return this->mostFrequentLabel;
}

ClassificationType ClassificationMostFrequent::getType() const {
    return ClassificationType::ClassificationMostFrequent;
}

ClassificationBase* ClassificationMostFrequent::clone() const {
    return new ClassificationMostFrequent(*this);
}
