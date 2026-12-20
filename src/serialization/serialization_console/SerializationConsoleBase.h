#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/SerializationBase.h"
#include "src/serialization/serialization_console/SerializationConsoleType.h"


class SerializationConsoleBase: public SerializationBase {
public:
    SerializationConsoleBase(const MyVector<uint8_t>& data);

    virtual SerializationConsoleType getConsoleType() const = 0;
    SerializationType getType() const override;
};
