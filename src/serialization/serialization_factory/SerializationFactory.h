#pragma once

#include <cstdint>

#include "src/serialization/serialization_factory/SerializationFactoryBase.h"


class SerializationFactory: public SerializationFactoryBase {
private:
    MyVector<uint8_t> readData(std::istream& is) const;

public:
    SerializationBase* create(SerializationType type,
        std::istream& is) const override;
};
