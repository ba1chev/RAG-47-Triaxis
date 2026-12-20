#pragma once

#include <iostream>

#include "src/metric/MetricBase.h"
#include "src/metric/MetricType.h"


class MetricFactoryBase {
public:
    virtual MetricBase* create(MetricType type, std::istream& is) const = 0;
    virtual ~MetricFactoryBase() = default;
};
