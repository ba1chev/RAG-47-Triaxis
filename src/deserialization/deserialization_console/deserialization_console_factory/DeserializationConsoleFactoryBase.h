#pragma once

#include "src/deserialization/deserialization_console/DeserializationConsoleBase.h"
#include "src/deserialization/deserialization_console/DeserializationConsoleType.h"


class DeserializationConsoleFactoryBase {
public:
    virtual DeserializationConsoleBase* create(DeserializationConsoleType type) const = 0;
    virtual ~DeserializationConsoleFactoryBase() = default;
};
