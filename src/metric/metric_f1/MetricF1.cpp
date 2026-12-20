#include "src/metric/metric_f1/MetricF1.h"
#include "src/metric/metric_precision/MetricPrecision.h"
#include "src/metric/metric_recall/MetricRecall.h"


MetricF1::MetricF1(const size_t label) {
    this->label = label;
}

double MetricF1::evaluate(const MetricConfusionMatrix& confusionMatrix) const {
    const double precision =
        MetricPrecision(this->label).evaluate(confusionMatrix);
    const double recall = MetricRecall(this->label).evaluate(confusionMatrix);

    // returning zero when both precision and recall are zero
    if (precision + recall == 0) {
        return 0;
    }

    return 2 * precision * recall / (precision + recall);
}

MetricType MetricF1::getType() const {
    return MetricType::MetricF1;
}

MetricBase* MetricF1::clone() const {
    return new MetricF1(*this);
}
