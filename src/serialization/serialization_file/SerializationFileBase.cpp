#include "src/serialization/serialization_file/SerializationFileBase.h"


SerializationFileBase::SerializationFileBase(const MyString& fileName,
    const MyVector<uint8_t>& data): SerializationBase(data) {
    this->fileName = fileName;
}

SerializationType SerializationFileBase::getType() const {
    return SerializationType::SerializationFile;
}
