#include <iostream>
#include <stdexcept>

#include "src/deserialization/deserialization_console/deserialization_console_json/DeserializationConsoleJSON.h"


MyVector<uint8_t> DeserializationConsoleJSON::deserialize() const {
    MyVector<uint8_t> data;
    // skipping leftover whitespace so reading starts on the next non-empty line
    std::cin >> std::ws;

    this->skipSpaces(std::cin);
    if (std::cin.get() != '[') {
        throw std::runtime_error("Invalid JSON format");
    }

    // accepting an empty array or comma separated values until the closing bracket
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

    // allowing only spaces after the closing bracket on the same line
    this->skipSpaces(std::cin);
    if (!this->isEnd(std::cin)) {
        throw std::runtime_error("Invalid JSON format");
    }

    // consuming the newline so the next read starts on a fresh line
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
