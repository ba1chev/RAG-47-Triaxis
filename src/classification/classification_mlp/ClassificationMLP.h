#pragma once

#include <cstddef>
#include <random>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/classification/ClassificationBase.h"


class ClassificationMLP: public ClassificationBase {
private:
    MyVector<size_t> hiddenLayerSizes;
    double learningRate = 0;
    size_t countOfEpochs = 0;
    size_t batchSize = 0;
    double regularization = 0;
    unsigned int seed = 0;
    size_t countOfClasses = 0;
    size_t countOfFeatures = 0;
    MyVector<MyMatrix<double>> weights;
    MyVector<MyVector<double>> biases;

    void initialize(std::mt19937& generator);
    MyVector<MyVector<double>> forward(const MyVector<double>& input) const;
    void backward(const MyVector<MyVector<double>>& activations,
        const size_t label, MyVector<MyMatrix<double>>& weightGradients,
        MyVector<MyVector<double>>& biasGradients) const;
    void clearGradients(MyVector<MyMatrix<double>>& weightGradients,
        MyVector<MyVector<double>>& biasGradients) const;
    void softmax(MyVector<double>& scores) const;
    void shuffle(MyVector<size_t>& indices, std::mt19937& generator) const;

protected:
    void fit(const MyMatrix<double>& inputs,
        const MyVector<size_t>& labels) override;

public:
    ClassificationMLP(const MyVector<size_t>& hiddenLayerSizes,
        const double learningRate, const size_t countOfEpochs,
        const size_t batchSize, const double regularization,
        const unsigned int seed);

    size_t predict(const MyVector<double>& input) const override;
    ClassificationType getType() const override;
    ClassificationBase* clone() const override;
};
