#include "src/serialization/serialization_file/SerializationFileBase.h"


SerializationFileBase::SerializationFileBase(const MyString& fileName,
    const MyVector<uint8_t>& data) {
    this->fileName = fileName;
    this->data = data;
}

SerializationType SerializationFileBase::getType() const {
    return SerializationType::SerializationFile;
}
