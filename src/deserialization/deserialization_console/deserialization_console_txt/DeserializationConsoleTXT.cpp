#include "src/deserialization/deserialization_console/deserialization_console_txt/DeserializationConsoleTXT.h"

#include <iostream>
#include <stdexcept>


MyVector<uint8_t> DeserializationConsoleTXT::deserialize() const {
    MyVector<uint8_t> data;
    std::cin >> std::ws;

    this->skipSpaces(std::cin);
    while (!this->isEnd(std::cin)) {
        data.pushBack(this->readByte(std::cin));
        this->skipSpaces(std::cin);
    }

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
