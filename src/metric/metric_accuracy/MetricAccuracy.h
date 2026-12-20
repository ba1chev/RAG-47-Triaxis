#pragma once

#include "src/metric/MetricBase.h"
#include "src/metric/metric_confusion_matrix/MetricConfusionMatrix.h"


class MetricAccuracy: public MetricBase {
protected:
    double evaluate(
        const MetricConfusionMatrix& confusionMatrix) const override;

public:
    MetricType getType() const override;
    MetricBase* clone() const override;
};
