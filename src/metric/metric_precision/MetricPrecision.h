#pragma once

#include <cstddef>

#include "src/metric/MetricBase.h"
#include "src/metric/metric_confusion_matrix/MetricConfusionMatrix.h"


class MetricPrecision: public MetricBase {
private:
    size_t label = 0;

public:
    explicit MetricPrecision(const size_t label);

    double evaluate(
        const MetricConfusionMatrix& confusionMatrix) const override;
    MetricType getType() const override;
    MetricBase* clone() const override;
};
