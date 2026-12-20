#pragma once

#include "src/serialization/serialization_file/serialization_file_factory/SerializationFileFactoryBase.h"


class SerializationFileFactory: public SerializationFileFactoryBase {
public:
    SerializationFileBase* create(SerializationFileType type,
        const MyString& fileName, const MyVector<uint8_t>& data) const override;
};
