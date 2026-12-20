#pragma once

#include "src/metric/MetricBase.h"
#include "src/metric/metric_confusion_matrix/MetricConfusionMatrix.h"


class MetricF1Macro: public MetricBase {
public:
    double evaluate(
        const MetricConfusionMatrix& confusionMatrix) const override;
    MetricType getType() const override;
    MetricBase* clone() const override;
};
