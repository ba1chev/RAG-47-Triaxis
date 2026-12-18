#pragma once

#include "src/utils/my_string/MyString.h"
#include "src/deserialization/DeserializationBase.h"
#include "src/deserialization/deserialization_file/DeserializationFileType.h"


class DeserializationFileBase: public DeserializationBase {
protected:
    MyString fileName;

public:
    DeserializationFileBase(const MyString& fileName);

    virtual DeserializationFileType getFileType() const = 0;
    DeserializationType getType() const override;
};
