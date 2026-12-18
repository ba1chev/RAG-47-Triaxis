#pragma once

#include "src/deserialization/DeserializationBase.h"
#include "src/deserialization/deserialization_console/DeserializationConsoleType.h"


class DeserializationConsoleBase: public DeserializationBase {
public:
    virtual DeserializationConsoleType getConsoleType() const = 0;
    DeserializationType getType() const override;
};
