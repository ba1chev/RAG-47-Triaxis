#pragma once

#include "src/serialization/SerializationType.h"


class SerializationBase {
public:
    virtual void serialize() const = 0;
    virtual SerializationType getType() const = 0;
    virtual SerializationBase* clone() const = 0;
    virtual ~SerializationBase() = default;
};
