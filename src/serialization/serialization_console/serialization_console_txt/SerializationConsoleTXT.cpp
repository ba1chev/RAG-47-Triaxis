#include "src/serialization/serialization_console/serialization_console_txt/SerializationConsoleTXT.h"

#include <iostream>


SerializationConsoleTXT::SerializationConsoleTXT(const MyVector<uint8_t>& data): SerializationConsoleBase(data) {
}

void SerializationConsoleTXT::serialize() const {
    for (size_t i = 0; i < this->data.getSize(); i++) {
        if (i > 0) {
            std::cout << " ";
        }
        std::cout << static_cast<unsigned int>(this->data[i]);
    }
    std::cout << std::endl;
}

SerializationConsoleType SerializationConsoleTXT::getConsoleType() const {
    return SerializationConsoleType::SerializationConsoleTXT;
}

SerializationBase* SerializationConsoleTXT::clone() const {
    return new SerializationConsoleTXT(*this);
}
