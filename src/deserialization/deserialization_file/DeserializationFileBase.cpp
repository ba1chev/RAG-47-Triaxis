#include "src/deserialization/deserialization_file/DeserializationFileBase.h"


DeserializationFileBase::DeserializationFileBase(const MyString& fileName) {
    this->fileName = fileName;
}

DeserializationType DeserializationFileBase::getType() const {
    return DeserializationType::DeserializationFile;
}
