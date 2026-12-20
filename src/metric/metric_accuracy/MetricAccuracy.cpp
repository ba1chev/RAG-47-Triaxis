#include "src/metric/metric_accuracy/MetricAccuracy.h"


double MetricAccuracy::evaluate(
    const MetricConfusionMatrix& confusionMatrix) const {
    // summing the diagonal to get the correctly classified examples
    size_t correct = 0;
    for (size_t c = 0; c < confusionMatrix.getCountOfClasses(); c++) {
        correct += confusionMatrix.getTruePositives(c);
    }

    return (double)correct / (double)confusionMatrix.getCountOfExamples();
}

MetricType MetricAccuracy::getType() const {
    return MetricType::MetricAccuracy;
}

MetricBase* MetricAccuracy::clone() const {
    return new MetricAccuracy(*this);
}
