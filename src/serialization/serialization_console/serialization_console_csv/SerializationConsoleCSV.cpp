#include <iostream>

#include "src/serialization/serialization_console/serialization_console_csv/SerializationConsoleCSV.h"


SerializationConsoleCSV::SerializationConsoleCSV(const MyVector<uint8_t>& data): SerializationConsoleBase(data) {
}

void SerializationConsoleCSV::serialize() const {
    // writing every byte as a number rather than a character, separated by commas
    for (size_t i = 0; i < this->data.getSize(); i++) {
        if (i > 0) {
            std::cout << ",";
        }
        std::cout << static_cast<unsigned int>(this->data[i]);
    }
    std::cout << std::endl;
}

SerializationConsoleType SerializationConsoleCSV::getConsoleType() const {
    return SerializationConsoleType::SerializationConsoleCSV;
}

SerializationBase* SerializationConsoleCSV::clone() const {
    return new SerializationConsoleCSV(*this);
}
