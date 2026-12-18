#pragma once

#include "src/deserialization/deserialization_console/deserialization_console_factory/DeserializationConsoleFactoryBase.h"


class DeserializationConsoleFactory: public DeserializationConsoleFactoryBase {
public:
    DeserializationConsoleBase* create(DeserializationConsoleType type) const override;
};
