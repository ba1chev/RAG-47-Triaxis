#pragma once

#include "src/metric/MetricBase.h"
#include "src/metric/MetricType.h"


class MetricFactoryBase {
public:
    virtual MetricBase* create(MetricType type) const = 0;
    virtual ~MetricFactoryBase() = default;
};
