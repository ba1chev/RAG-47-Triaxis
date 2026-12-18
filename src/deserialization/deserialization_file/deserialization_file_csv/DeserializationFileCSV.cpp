#include "src/deserialization/deserialization_file/deserialization_file_csv/DeserializationFileCSV.h"

#include <fstream>
#include <stdexcept>


DeserializationFileCSV::DeserializationFileCSV(const MyString& fileName): DeserializationFileBase(fileName) {
}

MyVector<uint8_t> DeserializationFileCSV::deserialize() const {
    std::ifstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for deserialization");
    }

    MyVector<uint8_t> data;

    this->skipSpaces(file);
    if (!this->isEnd(file)) {
        data.pushBack(this->readByte(file));
        this->skipSpaces(file);
        while (!this->isEnd(file)) {
            if (file.get() != ',') {
                throw std::runtime_error("Invalid CSV format");
            }
            this->skipSpaces(file);
            data.pushBack(this->readByte(file));
            this->skipSpaces(file);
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
