#pragma once

#include "src/utils/my_vector/MyVector.hpp"


typedef double (*ClassificationKNNDistance)(const MyVector<double>& left,
    const MyVector<double>& right);

double euclideanDistance(const MyVector<double>& left,
    const MyVector<double>& right);
double cosineDistance(const MyVector<double>& left,
    const MyVector<double>& right);
