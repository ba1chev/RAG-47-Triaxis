#include <iostream>
#include <stdexcept>

#include "src/deserialization/deserialization_console/deserialization_console_csv/DeserializationConsoleCSV.h"


MyVector<uint8_t> DeserializationConsoleCSV::deserialize() const {
    MyVector<uint8_t> data;
    std::cin >> std::ws;

    this->skipSpaces(std::cin);
    if (!this->isEnd(std::cin)) {
        data.pushBack(this->readByte(std::cin));
        this->skipSpaces(std::cin);
        while (!this->isEnd(std::cin)) {
            if (std::cin.get() != ',') {
                throw std::runtime_error("Invalid CSV format");
            }
            this->skipSpaces(std::cin);
            data.pushBack(this->readByte(std::cin));
            this->skipSpaces(std::cin);
        }
    }

    if (std::cin.peek() == '\n') {
        std::cin.get();
    }

    return data;
}

DeserializationConsoleType DeserializationConsoleCSV::getConsoleType() const {
    return DeserializationConsoleType::DeserializationConsoleCSV;
}

DeserializationBase* DeserializationConsoleCSV::clone() const {
    return new DeserializationConsoleCSV(*this);
}
