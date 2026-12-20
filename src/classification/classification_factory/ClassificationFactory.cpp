#include <stdexcept>

#include "src/classification/classification_factory/ClassificationFactory.h"
#include "src/classification/classification_knn/ClassificationKNN.h"
#include "src/classification/classification_knn/classification_knn_distance/ClassificationKNNDistanceType.h"
#include "src/classification/classification_naive_bayes/ClassificationNaiveBayes.h"
#include "src/classification/classification_softmax_regression/ClassificationSoftmaxRegression.h"
#include "src/classification/classification_mlp/ClassificationMLP.h"
#include "src/classification/classification_most_frequent/ClassificationMostFrequent.h"


size_t ClassificationFactory::readSize(std::istream& is) const {
    // reading as a signed number because "-1" would wrap around in size_t
    long long value = 0;
    is >> value;
    if (!is || value < 0) {
        throw std::runtime_error("Invalid classification input");
    }

    return (size_t)value;
}

double ClassificationFactory::readDouble(std::istream& is) const {
    double value = 0;
    is >> value;
    if (!is) {
        throw std::runtime_error("Invalid classification input");
    }

    return value;
}

ClassificationKNNDistance ClassificationFactory::readDistance(
    std::istream& is) const {
    int distanceTypeInt = 0;
    is >> distanceTypeInt;
    if (!is) {
        throw std::runtime_error("Invalid classification input");
    }

    const ClassificationKNNDistanceType distanceType =
        (ClassificationKNNDistanceType)distanceTypeInt;

    // mapping the distance type to its distance function
    switch (distanceType) {
        case ClassificationKNNDistanceType::ClassificationKNNDistanceEuclidean: {
            return euclideanDistance;
        }
        case ClassificationKNNDistanceType::ClassificationKNNDistanceCosine: {
            return cosineDistance;
        }
        default: {
            throw std::runtime_error("Not supported distance type");
        }
    }
}

MyVector<size_t> ClassificationFactory::readHiddenLayerSizes(
    std::istream& is) const {
    // reading the count of hidden layers followed by the size of each one
    const size_t countOfHiddenLayers = this->readSize(is);

    MyVector<size_t> hiddenLayerSizes;
    for (size_t i = 0; i < countOfHiddenLayers; i++) {
        hiddenLayerSizes.pushBack(this->readSize(is));
    }

    return hiddenLayerSizes;
}

ClassificationBase* ClassificationFactory::create(ClassificationType type,
    std::istream& is) const {
    switch (type) {
        case ClassificationType::ClassificationKNN: {
            // reading k followed by the distance type
            const size_t k = this->readSize(is);
            const ClassificationKNNDistance distance = this->readDistance(is);

            return new ClassificationKNN(k, distance);
        }
        case ClassificationType::ClassificationNaiveBayes: {
            // reading the smoothing parameter
            const double alpha = this->readDouble(is);

            return new ClassificationNaiveBayes(alpha);
        }
        case ClassificationType::ClassificationSoftmaxRegression: {
            // reading learning rate, epochs, batch size, l2 and seed
            const double learningRate = this->readDouble(is);
            const size_t countOfEpochs = this->readSize(is);
            const size_t batchSize = this->readSize(is);
            const double regularization = this->readDouble(is);
            const unsigned int seed = (unsigned int)this->readSize(is);

            return new ClassificationSoftmaxRegression(learningRate,
                countOfEpochs, batchSize, regularization, seed);
        }
        case ClassificationType::ClassificationMLP: {
            // reading hidden layer sizes, then the softmax parameters
            const MyVector<size_t> hiddenLayerSizes =
                this->readHiddenLayerSizes(is);
            const double learningRate = this->readDouble(is);
            const size_t countOfEpochs = this->readSize(is);
            const size_t batchSize = this->readSize(is);
            const double regularization = this->readDouble(is);
            const unsigned int seed = (unsigned int)this->readSize(is);

            return new ClassificationMLP(hiddenLayerSizes, learningRate,
                countOfEpochs, batchSize, regularization, seed);
        }
        case ClassificationType::ClassificationMostFrequent: {
            return new ClassificationMostFrequent();
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
