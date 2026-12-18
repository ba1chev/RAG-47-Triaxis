#pragma once

#include "src/serealization/serialization_factory/SerializationFactoryBase.h"


class SerializationFactory: public SerializationFactoryBase {
public:
    SerializationBase* create(SerializationType type,
        std::istream& is) const override;
};
