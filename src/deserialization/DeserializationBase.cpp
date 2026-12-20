#include <cctype>
#include <stdexcept>

#include "src/deserialization/DeserializationBase.h"


bool DeserializationBase::isEnd(std::istream& is) const {
    // a line ends at a newline or at the end of the input
    int ch = is.peek();
    return ch == std::char_traits<char>::eof() || ch == '\n';
}

bool DeserializationBase::isEndOfFile(std::istream& is) const {
    return is.peek() == std::char_traits<char>::eof();
}

void DeserializationBase::skipSpaces(std::istream& is) const {
    // skipping spaces on the current line without crossing a newline
    while (is.peek() == ' ' || is.peek() == '\t' || is.peek() == '\r') {
        is.get();
    }
}

void DeserializationBase::skipSpacesAndNewLines(std::istream& is) const {
    while (is.peek() != std::char_traits<char>::eof()
           && std::isspace(is.peek())) {
        is.get();
    }
}

uint8_t DeserializationBase::readByte(std::istream& is) const {
    if (!std::isdigit(is.peek())) {
        throw std::runtime_error("Expected a byte value");
    }

    // accumulating the decimal digits and failing as soon as the value exceeds 255
    unsigned int value = 0;
    while (std::isdigit(is.peek())) {
        value = value * 10 + (is.get() - '0');
        if (value > UINT8_MAX) {
            throw std::runtime_error("Byte value out of range");
        }
    }

    return (uint8_t)value;
}
