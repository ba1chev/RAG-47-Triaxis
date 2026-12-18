#pragma once

#include <cstdint>
#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/serealization/serialization_file/SerializationFileBase.h"


class SerializationFileJSON: public SerializationFileBase {
private:
    MyString fileName;
    MyVector<uint8_t> data;
    
public:
    SerializationFileJSON(const MyString& fileName, 
        const MyVector<uint8_t>& data);

    void serialize() const override;
    SerializationFileType getFileType() const override;
    SerializationBase* clone() const override;
};
