#include "src/serealization/serialization_console/SerializationConsoleBase.h"


SerializationConsoleBase::SerializationConsoleBase(const MyVector<uint8_t>& data) {
    this->data = data;
}

SerializationType SerializationConsoleBase::getType() const {
    return SerializationType::SerializationConsole;
}
