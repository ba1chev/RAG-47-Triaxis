#include <fstream>
#include <stdexcept>

#include "src/deserialization/deserialization_file/deserialization_file_json/DeserializationFileJSON.h"


DeserializationFileJSON::DeserializationFileJSON(const MyString& fileName): DeserializationFileBase(fileName) {
}

MyVector<uint8_t> DeserializationFileJSON::deserialize() const {
    std::ifstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for deserialization");
    }

    MyVector<uint8_t> data;

    this->skipSpacesAndNewLines(file);
    if (file.get() != '[') {
        throw std::runtime_error("Invalid JSON format");
    }

    // accepting an empty array or comma separated values until the closing bracket
    this->skipSpacesAndNewLines(file);
    if (file.peek() == ']') {
        file.get();
    }
    else {
        data.pushBack(this->readByte(file));
        this->skipSpacesAndNewLines(file);
        while (file.peek() == ',') {
            file.get();
            this->skipSpacesAndNewLines(file);
            data.pushBack(this->readByte(file));
            this->skipSpacesAndNewLines(file);
        }
        if (file.get() != ']') {
            throw std::runtime_error("Invalid JSON format");
        }
    }

    // allowing only whitespace after the closing bracket
    this->skipSpacesAndNewLines(file);
    if (!this->isEndOfFile(file)) {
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
