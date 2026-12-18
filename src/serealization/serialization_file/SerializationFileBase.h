#pragma once

#include "src/serealization/SerializationBase.h"
#include "src/serealization/serialization_file/SerializationFileType.h"


class SerializationFileBase: public SerializationBase {
public:
    virtual SerializationFileType getFileType() const = 0;
    SerializationType getType() const override;
};