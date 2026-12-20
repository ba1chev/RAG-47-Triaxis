#include "src/serialization/serialization_console/SerializationConsoleBase.h"


SerializationConsoleBase::SerializationConsoleBase(const MyVector<uint8_t>& data): SerializationBase(data) {
}

SerializationType SerializationConsoleBase::getType() const {
    return SerializationType::SerializationConsole;
}
