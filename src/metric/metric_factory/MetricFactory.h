#pragma once

#include "src/metric/metric_factory/MetricFactoryBase.h"


class MetricFactory: public MetricFactoryBase {
public:
    MetricBase* create(MetricType type) const override;
};
