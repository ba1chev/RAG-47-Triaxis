#pragma once

#include <cstddef>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationBase.h"


class ClassificationNaiveBayes: public ClassificationBase {
private:
    double alpha = 0;
    size_t countOfClasses = 0;
    size_t countOfWords = 0;
    MyVector<double> priors;
    MyMatrix<double> likelihoods;

    void validateWordCounts(const MyVector<double>& wordCounts) const;
    MyVector<size_t> countMessages(const MyVector<size_t>& labels,
        const size_t countOfClasses) const;
    MyMatrix<double> countWords(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels, const size_t countOfClasses) const;
    MyVector<double> computePriors(const MyVector<size_t>& countOfMessages,
        const size_t countOfAllMessages) const;
    MyMatrix<double> computeLikelihoods(const MyMatrix<double>& wordCounts) const;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) override;

public:
    explicit ClassificationNaiveBayes(const double alpha);

    size_t predict(const MyVector<double>& input) const override;
    ClassificationType getType() const override;
    ClassificationBase* clone() const override;
};
