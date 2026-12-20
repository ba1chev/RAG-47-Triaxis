#pragma once

#include <cstddef>
#include <iostream>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"


class MetricConfusionMatrix {
private:
    MyMatrix<size_t> counts;
    size_t countOfClasses = 0;
    size_t countOfExamples = 0;

public:
    MetricConfusionMatrix(const MyVector<size_t>& predictions,
        const MyVector<size_t>& labels);

    const MyVector<size_t>& operator [] (const size_t index) const;

    size_t getCountOfClasses() const;
    size_t getCountOfExamples() const;
    size_t getTruePositives(const size_t label) const;
    size_t getFalsePositives(const size_t label) const;
    size_t getFalseNegatives(const size_t label) const;
    bool isClassPresent(const size_t label) const;

    friend std::ostream& operator << (std::ostream& os,
        const MetricConfusionMatrix& confusionMatrix);
};
