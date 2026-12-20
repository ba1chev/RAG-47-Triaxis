#include "src/metric/metric_recall/MetricRecall.h"


MetricRecall::MetricRecall(const size_t label) {
    this->label = label;
}

double MetricRecall::evaluate(
    const MetricConfusionMatrix& confusionMatrix) const {
    const size_t truePositives = confusionMatrix.getTruePositives(this->label);
    const size_t falseNegatives =
        confusionMatrix.getFalseNegatives(this->label);

    // returning zero when the label never occurs
    if (truePositives + falseNegatives == 0) {
        return 0;
    }

    return (double)truePositives / (double)(truePositives + falseNegatives);
}

MetricType MetricRecall::getType() const {
    return MetricType::MetricRecall;
}

MetricBase* MetricRecall::clone() const {
    return new MetricRecall(*this);
}
