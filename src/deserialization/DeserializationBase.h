#pragma once

#include <cstdint>
#include <iostream>

#include "src/utils/my_vector/MyVector.hpp"
#include "src/deserialization/DeserializationType.h"


class DeserializationBase {
protected:
    bool isEnd(std::istream& is) const;
    bool isEndOfFile(std::istream& is) const;
    void skipSpaces(std::istream& is) const;
    void skipSpacesAndNewLines(std::istream& is) const;
    uint8_t readByte(std::istream& is) const;

public:
    virtual MyVector<uint8_t> deserialize() const = 0;
    virtual DeserializationType getType() const = 0;
    virtual DeserializationBase* clone() const = 0;
    virtual ~DeserializationBase() = default;
};
