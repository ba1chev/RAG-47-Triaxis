#include "src/metric/metric_f1_macro/MetricF1Macro.h"


double MetricF1Macro::evaluate(
    const MetricConfusionMatrix& confusionMatrix) const {
    double sum = 0;
    size_t countOfPresentClasses = 0;

    for (size_t c = 0; c < confusionMatrix.getCountOfClasses(); c++) {
        if (!confusionMatrix.isClassPresent(c)) {
            continue;
        }

        const double truePositives =
            (double)confusionMatrix.getTruePositives(c);
        const double falsePositives =
            (double)confusionMatrix.getFalsePositives(c);
        const double falseNegatives =
            (double)confusionMatrix.getFalseNegatives(c);

        sum += 2 * truePositives
            / (2 * truePositives + falsePositives + falseNegatives);
        countOfPresentClasses += 1;
    }

    return sum / (double)countOfPresentClasses;
}

MetricType MetricF1Macro::getType() const {
    return MetricType::MetricF1Macro;
}

MetricBase* MetricF1Macro::clone() const {
    return new MetricF1Macro(*this);
}
