#include <cmath>
#include <stdexcept>

#include "src/classification/classification_knn/classification_knn_distance/ClassificationKNNDistance.h"


double euclideanDistance(const MyVector<double>& left,
    const MyVector<double>& right) {
    if (left.getSize() != right.getSize()) {
        throw std::invalid_argument("Vectors must have the same size");
    }

    double sum = 0;
    for (size_t i = 0; i < left.getSize(); i++) {
        const double difference = left[i] - right[i];
        sum += difference * difference;
    }

    return std::sqrt(sum);
}

double cosineDistance(const MyVector<double>& left,
    const MyVector<double>& right) {
    if (left.getSize() != right.getSize()) {
        throw std::invalid_argument("Vectors must have the same size");
    }

    double dotProduct = 0;
    double leftNorm = 0;
    double rightNorm = 0;
    for (size_t i = 0; i < left.getSize(); i++) {
        dotProduct += left[i] * right[i];
        leftNorm += left[i] * left[i];
        rightNorm += right[i] * right[i];
    }

    if (leftNorm == 0 || rightNorm == 0) {
        return 1;
    }

    return 1 - dotProduct / (std::sqrt(leftNorm) * std::sqrt(rightNorm));
}
