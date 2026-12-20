#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/serialization_console/SerializationConsoleBase.h"


class SerializationConsoleJSON: public SerializationConsoleBase {
public:
    SerializationConsoleJSON(const MyVector<uint8_t>& data);

    void serialize() const override;
    SerializationConsoleType getConsoleType() const override;
    SerializationBase* clone() const override;
};
