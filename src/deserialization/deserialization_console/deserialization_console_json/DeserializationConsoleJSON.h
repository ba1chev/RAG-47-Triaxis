#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/deserialization/deserialization_console/DeserializationConsoleBase.h"


class DeserializationConsoleJSON: public DeserializationConsoleBase {
public:
    MyVector<uint8_t> deserialize() const override;
    DeserializationConsoleType getConsoleType() const override;
    DeserializationBase* clone() const override;
};
