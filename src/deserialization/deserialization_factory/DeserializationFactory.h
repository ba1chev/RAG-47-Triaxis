#pragma once

#include "src/deserialization/deserialization_factory/DeserializationFactoryBase.h"


class DeserializationFactory: public DeserializationFactoryBase {
public:
    DeserializationBase* create(DeserializationType type,
        std::istream& is) const override;
};
