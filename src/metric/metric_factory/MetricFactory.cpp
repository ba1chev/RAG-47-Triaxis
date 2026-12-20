#include <stdexcept>

#include "src/metric/metric_accuracy/MetricAccuracy.h"
#include "src/metric/metric_f1_macro/MetricF1Macro.h"
#include "src/metric/metric_precision/MetricPrecision.h"
#include "src/metric/metric_recall/MetricRecall.h"
#include "src/metric/metric_f1/MetricF1.h"
#include "src/metric/metric_factory/MetricFactory.h"


size_t MetricFactory::readLabel(std::istream& is) const {
    // reading as signed so negative labels are rejected instead of wrapping
    long long label = 0;
    is >> label;
    if (!is || label < 0) {
        throw std::runtime_error("Invalid metric input");
    }

    return (size_t)label;
}

MetricBase* MetricFactory::create(MetricType type, std::istream& is) const {
    switch (type) {
        case MetricType::MetricAccuracy: {
            return new MetricAccuracy();
        }
        case MetricType::MetricF1Macro: {
            return new MetricF1Macro();
        }
        case MetricType::MetricPrecision: {
            // reading the class the per-class metric is computed for
            const size_t label = this->readLabel(is);
            return new MetricPrecision(label);
        }
        case MetricType::MetricRecall: {
            const size_t label = this->readLabel(is);
            return new MetricRecall(label);
        }
        case MetricType::MetricF1: {
            const size_t label = this->readLabel(is);
            return new MetricF1(label);
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
