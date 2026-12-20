#include <iostream>

#include "src/serialization/serialization_console/serialization_console_json/SerializationConsoleJSON.h"


SerializationConsoleJSON::SerializationConsoleJSON(const MyVector<uint8_t>& data): SerializationConsoleBase(data) {
}

void SerializationConsoleJSON::serialize() const {
    // writing every byte as a number rather than a character inside a JSON array
    std::cout << '[';
    for (size_t i = 0; i < this->data.getSize(); i++) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << static_cast<unsigned int>(this->data[i]);
    }
    std::cout << ']';
    std::cout << std::endl;
}

SerializationConsoleType SerializationConsoleJSON::getConsoleType() const {
    return SerializationConsoleType::SerializationConsoleJSON;
}

SerializationBase* SerializationConsoleJSON::clone() const {
    return new SerializationConsoleJSON(*this);
}
