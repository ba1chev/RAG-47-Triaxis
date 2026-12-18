#pragma once

#include "src/utils/my_string/MyString.h"
#include "src/deserialization/deserialization_file/DeserializationFileBase.h"
#include "src/deserialization/deserialization_file/DeserializationFileType.h"


class DeserializationFileFactoryBase {
public:
    virtual DeserializationFileBase* create(DeserializationFileType type,
        const MyString& fileName) const = 0;
    virtual ~DeserializationFileFactoryBase() = default;
};
