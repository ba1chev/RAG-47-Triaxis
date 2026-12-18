#pragma once

#include <cstdint>
#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/serealization/SerializationBase.h"
#include "src/serealization/serialization_file/SerializationFileType.h"


class SerializationFileBase: public SerializationBase {
protected:
    MyString fileName;
    MyVector<uint8_t> data;

public:
    SerializationFileBase(const MyString& fileName, 
        const MyVector<uint8_t>& data);

    virtual SerializationFileType getFileType() const = 0;
    SerializationType getType() const override;
};