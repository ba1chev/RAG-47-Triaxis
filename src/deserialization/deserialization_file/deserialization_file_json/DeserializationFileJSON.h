#pragma once

#include <cstdint>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/deserialization/deserialization_file/DeserializationFileBase.h"


class DeserializationFileJSON: public DeserializationFileBase {
public:
    DeserializationFileJSON(const MyString& fileName);

    MyVector<uint8_t> deserialize() const override;
    DeserializationFileType getFileType() const override;
    DeserializationBase* clone() const override;
};
