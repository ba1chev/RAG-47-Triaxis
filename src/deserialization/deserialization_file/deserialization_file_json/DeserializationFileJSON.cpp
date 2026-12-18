#include "src/deserialization/deserialization_file/deserialization_file_json/DeserializationFileJSON.h"

#include <fstream>
#include <stdexcept>


DeserializationFileJSON::DeserializationFileJSON(const MyString& fileName): DeserializationFileBase(fileName) {
}

MyVector<uint8_t> DeserializationFileJSON::deserialize() const {
    std::ifstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for deserialization");
    }

    MyVector<uint8_t> data;

    this->skipSpaces(file);
    if (file.get() != '[') {
        throw std::runtime_error("Invalid JSON format");
    }

    this->skipSpaces(file);
    if (file.peek() == ']') {
        file.get();
    }
    else {
        data.pushBack(this->readByte(file));
        this->skipSpaces(file);
        while (file.peek() == ',') {
            file.get();
            this->skipSpaces(file);
            data.pushBack(this->readByte(file));
            this->skipSpaces(file);
        }
        if (file.get() != ']') {
            throw std::runtime_error("Invalid JSON format");
        }
    }

    this->skipSpaces(file);
    if (!this->isEnd(file)) {
        throw std::runtime_error("Invalid JSON format");
    }

    file.close();

    return data;
}

DeserializationFileType DeserializationFileJSON::getFileType() const {
    return DeserializationFileType::DeserializationFileJSON;
}

DeserializationBase* DeserializationFileJSON::clone() const {
    return new DeserializationFileJSON(*this);
}
