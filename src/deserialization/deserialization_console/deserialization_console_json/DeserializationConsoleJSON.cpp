#include <iostream>
#include <stdexcept>

#include "src/deserialization/deserialization_console/deserialization_console_json/DeserializationConsoleJSON.h"


MyVector<uint8_t> DeserializationConsoleJSON::deserialize() const {
    MyVector<uint8_t> data;
    std::cin >> std::ws;

    this->skipSpaces(std::cin);
    if (std::cin.get() != '[') {
        throw std::runtime_error("Invalid JSON format");
    }

    this->skipSpaces(std::cin);
    if (std::cin.peek() == ']') {
        std::cin.get();
    }
    else {
        data.pushBack(this->readByte(std::cin));
        this->skipSpaces(std::cin);
        while (std::cin.peek() == ',') {
            std::cin.get();
            this->skipSpaces(std::cin);
            data.pushBack(this->readByte(std::cin));
            this->skipSpaces(std::cin);
        }
        if (std::cin.get() != ']') {
            throw std::runtime_error("Invalid JSON format");
        }
    }

    this->skipSpaces(std::cin);
    if (!this->isEnd(std::cin)) {
        throw std::runtime_error("Invalid JSON format");
    }

    if (std::cin.peek() == '\n') {
        std::cin.get();
    }

    return data;
}

DeserializationConsoleType DeserializationConsoleJSON::getConsoleType() const {
    return DeserializationConsoleType::DeserializationConsoleJSON;
}

DeserializationBase* DeserializationConsoleJSON::clone() const {
    return new DeserializationConsoleJSON(*this);
}
