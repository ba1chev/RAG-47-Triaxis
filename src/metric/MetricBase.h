#pragma once

#include <cstddef>
#include "src/utils/my_vector/MyVector.hpp"
#include "src/metric/MetricType.h"
#include "src/metric/metric_confusion_matrix/MetricConfusionMatrix.h"


class MetricBase {
protected:
    virtual double evaluate(
        const MetricConfusionMatrix& confusionMatrix) const = 0;

public:
    double compute(const MyVector<size_t>& predictions,
        const MyVector<size_t>& labels) const;

    virtual MetricType getType() const = 0;
    virtual MetricBase* clone() const = 0;
    virtual ~MetricBase() = default;
};
