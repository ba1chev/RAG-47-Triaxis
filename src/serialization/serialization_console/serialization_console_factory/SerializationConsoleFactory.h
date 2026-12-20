#pragma once

#include "src/serialization/serialization_console/serialization_console_factory/SerializationConsoleFactoryBase.h"


class SerializationConsoleFactory: public SerializationConsoleFactoryBase {
public:
    SerializationConsoleBase* create(SerializationConsoleType type,
        const MyVector<uint8_t>& data) const override;
};
