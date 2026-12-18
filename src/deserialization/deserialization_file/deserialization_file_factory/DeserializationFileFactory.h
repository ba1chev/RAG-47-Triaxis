#pragma once

#include "src/deserialization/deserialization_file/deserialization_file_factory/DeserializationFileFactoryBase.h"


class DeserializationFileFactory: public DeserializationFileFactoryBase {
public:
    DeserializationFileBase* create(DeserializationFileType type,
        const MyString& fileName) const override;
};
