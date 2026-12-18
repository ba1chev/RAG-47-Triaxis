#include "src/serealization/serialization_file/serialization_file_json/SerializationFileJSON.h"

#include <fstream>
#include <stdexcept>


SerializationFileJSON::SerializationFileJSON(const MyString& fileName, 
    const MyVector<uint8_t>& data) {
    this->fileName = fileName;
    this->data = data;
}

void SerializationFileJSON::serialize() const {
    std::ofstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for serialization");
    }

    file << '[';
    for (size_t i = 0; i < this->data.getSize(); i++) {
        if (i > 0) {
            file << ", ";
        }
        file << static_cast<unsigned int>(this->data[i]);
    }
    file << ']';
    file.close();
}

SerializationFileType SerializationFileJSON::getFileType() const {
    return SerializationFileType::SerializationFileJSON;
}

SerializationBase* SerializationFileJSON::clone() const {
    return new SerializationFileJSON(*this);
}