#include <iostream>
#include <stdexcept>

#include "src/deserialization/deserialization_console/deserialization_console_txt/DeserializationConsoleTXT.h"


MyVector<uint8_t> DeserializationConsoleTXT::deserialize() const {
    MyVector<uint8_t> data;
    // skipping leftover whitespace so reading starts on the next non-empty line
    std::cin >> std::ws;

    // reading space separated values until the end of the line
    this->skipSpaces(std::cin);
    while (!this->isEnd(std::cin)) {
        data.pushBack(this->readByte(std::cin));
        this->skipSpaces(std::cin);
    }

    // consuming the newline so the next read starts on a fresh line
    if (std::cin.peek() == '\n') {
        std::cin.get();
    }

    return data;
}

DeserializationConsoleType DeserializationConsoleTXT::getConsoleType() const {
    return DeserializationConsoleType::DeserializationConsoleTXT;
}

DeserializationBase* DeserializationConsoleTXT::clone() const {
    return new DeserializationConsoleTXT(*this);
}
