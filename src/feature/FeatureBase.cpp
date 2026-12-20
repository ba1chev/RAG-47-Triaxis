#include <stdexcept>

#include "src/feature/FeatureBase.h"


void FeatureBase::validate(const MyVector<MyString>& questions) const {
    if (questions.isEmpty()) {
        throw std::invalid_argument("Feature data is empty");
    }
}

void FeatureBase::fit(const MyVector<MyString>& questions) {
    this->validate(questions);
    this->learn(questions);
}

MyMatrix<double> FeatureBase::transformAll(
    const MyVector<MyString>& questions) const {
    this->validate(questions);

    // stacking the feature vectors of all questions as matrix rows
    MyMatrix<double> result(questions.getSize(), this->getCountOfFeatures());
    for (size_t i = 0; i < questions.getSize(); i++) {
        const MyVector<double> features = this->transform(questions[i]);
        for (size_t j = 0; j < features.getSize(); j++) {
            result(i, j) = features[j];
        }
    }

    return result;
}
