#include <fstream>
#include <stdexcept>

#include "src/deserialization/deserialization_file/deserialization_file_csv/DeserializationFileCSV.h"


DeserializationFileCSV::DeserializationFileCSV(const MyString& fileName): DeserializationFileBase(fileName) {
}

MyVector<uint8_t> DeserializationFileCSV::deserialize() const {
    std::ifstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for deserialization");
    }

    MyVector<uint8_t> data;

    // reading the first value and then a comma before every next value
    this->skipSpacesAndNewLines(file);
    if (!this->isEndOfFile(file)) {
        data.pushBack(this->readByte(file));
        this->skipSpacesAndNewLines(file);
        while (!this->isEndOfFile(file)) {
            if (file.get() != ',') {
                throw std::runtime_error("Invalid CSV format");
            }
            this->skipSpacesAndNewLines(file);
            data.pushBack(this->readByte(file));
            this->skipSpacesAndNewLines(file);
        }
    }

    file.close();

    return data;
}

DeserializationFileType DeserializationFileCSV::getFileType() const {
    return DeserializationFileType::DeserializationFileCSV;
}

DeserializationBase* DeserializationFileCSV::clone() const {
    return new DeserializationFileCSV(*this);
}
