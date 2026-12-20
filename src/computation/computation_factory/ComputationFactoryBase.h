#pragma once

#include <iostream>

#include "src/computation/ComputationBase.h"
#include "src/computation/ComputationType.h"


class ComputationFactoryBase {
public:
    virtual ComputationBase* create(ComputationType type,
        std::istream& is) const = 0;
    virtual ~ComputationFactoryBase() = default;
};
