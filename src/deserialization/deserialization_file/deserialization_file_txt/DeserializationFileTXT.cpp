#include <fstream>
#include <stdexcept>

#include "src/deserialization/deserialization_file/deserialization_file_txt/DeserializationFileTXT.h"


DeserializationFileTXT::DeserializationFileTXT(const MyString& fileName): DeserializationFileBase(fileName) {
}

MyVector<uint8_t> DeserializationFileTXT::deserialize() const {
    std::ifstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for deserialization");
    }

    MyVector<uint8_t> data;

    // reading whitespace separated values until the end of the file
    this->skipSpacesAndNewLines(file);
    while (!this->isEndOfFile(file)) {
        data.pushBack(this->readByte(file));
        this->skipSpacesAndNewLines(file);
    }

    file.close();

    return data;
}

DeserializationFileType DeserializationFileTXT::getFileType() const {
    return DeserializationFileType::DeserializationFileTXT;
}

DeserializationBase* DeserializationFileTXT::clone() const {
    return new DeserializationFileTXT(*this);
}
