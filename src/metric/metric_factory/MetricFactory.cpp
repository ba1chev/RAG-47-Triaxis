#include "src/metric/metric_accuracy/MetricAccuracy.h"
#include "src/metric/metric_f1_macro/MetricF1Macro.h"
#include "src/metric/metric_factory/MetricFactory.h"

#include <stdexcept>


MetricBase* MetricFactory::create(MetricType type) const {
    switch (type) {
        case MetricType::MetricAccuracy: {
            return new MetricAccuracy();
        }
        case MetricType::MetricF1Macro: {
            return new MetricF1Macro();
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
