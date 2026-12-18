#include "src/serealization/serialization_file/serialization_file_txt/SerializationFileTXT.h"

#include <fstream>
#include <stdexcept>


SerializationFileTXT::SerializationFileTXT(const MyString& fileName, 
    const MyVector<uint8_t>& data) {
    this->fileName = fileName;
    this->data = data;
}

void SerializationFileTXT::serialize() const {
    std::ofstream file(this->fileName.getData());
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for serialization");
    }

    for (size_t i = 0; i < this->data.getSize(); i++) {
        if (i > 0) {
            file << ' ';
        }
        file << static_cast<unsigned int>(this->data[i]);
    }
    file.close();
}

SerializationFileType SerializationFileTXT::getFileType() const {
    return SerializationFileType::SerializationFileTXT;
}

SerializationBase* SerializationFileTXT::clone() const {
    return new SerializationFileTXT(*this);
}
