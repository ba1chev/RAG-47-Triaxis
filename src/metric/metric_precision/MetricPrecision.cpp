#include "src/metric/metric_precision/MetricPrecision.h"


MetricPrecision::MetricPrecision(const size_t label) {
    this->label = label;
}

double MetricPrecision::evaluate(
    const MetricConfusionMatrix& confusionMatrix) const {
    const size_t truePositives = confusionMatrix.getTruePositives(this->label);
    const size_t falsePositives =
        confusionMatrix.getFalsePositives(this->label);

    // returning zero when the label is never predicted
    if (truePositives + falsePositives == 0) {
        return 0;
    }

    return (double)truePositives / (double)(truePositives + falsePositives);
}

MetricType MetricPrecision::getType() const {
    return MetricType::MetricPrecision;
}

MetricBase* MetricPrecision::clone() const {
    return new MetricPrecision(*this);
}
