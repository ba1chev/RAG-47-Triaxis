#pragma once

#include <cstdint>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/SerializationBase.h"
#include "src/serialization/serialization_file/SerializationFileType.h"


class SerializationFileBase: public SerializationBase {
protected:
    MyString fileName;

public:
    SerializationFileBase(const MyString& fileName,
        const MyVector<uint8_t>& data);

    virtual SerializationFileType getFileType() const = 0;
    SerializationType getType() const override;
};
