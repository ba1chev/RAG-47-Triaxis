#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/SerializationType.h"


class SerializationBase {
protected:
    MyVector<uint8_t> data;

public:
    explicit SerializationBase(const MyVector<uint8_t>& data);

    void setData(const MyVector<uint8_t>& data);
    virtual void serialize() const = 0;
    virtual SerializationType getType() const = 0;
    virtual SerializationBase* clone() const = 0;
    virtual ~SerializationBase() = default;
};
