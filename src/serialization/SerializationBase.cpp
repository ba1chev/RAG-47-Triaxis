#include "src/serialization/SerializationBase.h"


SerializationBase::SerializationBase(const MyVector<uint8_t>& data) {
    this->data = data;
}

void SerializationBase::setData(const MyVector<uint8_t>& data) {
    this->data = data;
}
