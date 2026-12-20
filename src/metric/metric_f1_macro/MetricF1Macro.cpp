#include "src/metric/metric_f1_macro/MetricF1Macro.h"
#include "src/metric/metric_f1/MetricF1.h"


double MetricF1Macro::evaluate(
    const MetricConfusionMatrix& confusionMatrix) const {
    double sum = 0;
    size_t countOfPresentClasses = 0;

    // skipping classes that never occur so they do not drag the average down
    for (size_t c = 0; c < confusionMatrix.getCountOfClasses(); c++) {
        if (!confusionMatrix.isClassPresent(c)) {
            continue;
        }

        sum += MetricF1(c).evaluate(confusionMatrix);
        countOfPresentClasses += 1;
    }

    // dividing safely since non-empty labels guarantee a present class
    return sum / (double)countOfPresentClasses;
}

MetricType MetricF1Macro::getType() const {
    return MetricType::MetricF1Macro;
}

MetricBase* MetricF1Macro::clone() const {
    return new MetricF1Macro(*this);
}
