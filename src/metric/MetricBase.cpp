#include "src/metric/MetricBase.h"


double MetricBase::compute(const MyVector<size_t>& predictions,
    const MyVector<size_t>& labels) const {
    const MetricConfusionMatrix confusionMatrix(predictions, labels);
    return this->evaluate(confusionMatrix);
}
