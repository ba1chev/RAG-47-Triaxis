#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/serialization_console/SerializationConsoleBase.h"
#include "src/serialization/serialization_console/SerializationConsoleType.h"


class SerializationConsoleFactoryBase {
public:
    virtual SerializationConsoleBase* create(SerializationConsoleType type,
        const MyVector<uint8_t>& data) const = 0;
    virtual ~SerializationConsoleFactoryBase() = default;
};
