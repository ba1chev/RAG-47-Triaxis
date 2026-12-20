#pragma once

#include <cstdint>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/serialization_file/SerializationFileBase.h"
#include "src/serialization/serialization_file/SerializationFileType.h"


class SerializationFileFactoryBase {
public:
    virtual SerializationFileBase* create(SerializationFileType type,
        const MyString& fileName, const MyVector<uint8_t>& data) const = 0;
    virtual ~SerializationFileFactoryBase() = default;
};
