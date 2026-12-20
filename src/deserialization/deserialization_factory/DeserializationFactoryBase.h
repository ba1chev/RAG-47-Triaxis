#pragma once

#include <iostream>

#include "src/deserialization/DeserializationBase.h"
#include "src/deserialization/DeserializationType.h"


class DeserializationFactoryBase {
public:
    virtual DeserializationBase* create(DeserializationType type,
        std::istream& is) const = 0;
    virtual ~DeserializationFactoryBase() = default;
};
