#pragma once

#include <cstddef>
#include <iostream>

#include "src/metric/metric_factory/MetricFactoryBase.h"


class MetricFactory: public MetricFactoryBase {
private:
    size_t readLabel(std::istream& is) const;

public:
    MetricBase* create(MetricType type, std::istream& is) const override;
};
