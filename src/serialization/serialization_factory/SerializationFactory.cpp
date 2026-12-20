#include <cstdint>
#include <stdexcept>

#include "src/serialization/serialization_factory/SerializationFactory.h"
#include "src/serialization/serialization_file/serialization_file_factory/SerializationFileFactory.h"
#include "src/serialization/serialization_console/serialization_console_factory/SerializationConsoleFactory.h"


MyVector<uint8_t> SerializationFactory::readData(std::istream& is) const {
    // reading the count of bytes followed by the bytes themselves
    MyVector<uint8_t> data;
    size_t dataSize = 0;
    is >> dataSize;

    for (size_t i = 0; i < dataSize && is; i++) {
        unsigned int byte = 0;
        is >> byte;
        if (byte > UINT8_MAX) {
            throw std::runtime_error("Byte value out of range");
        }
        data.pushBack((uint8_t)byte);
    }

    return data;
}

SerializationBase* SerializationFactory::create(SerializationType type,
    std::istream& is) const {
    switch (type) {
        case SerializationType::SerializationFile: {
            // reading the file name, the data and the file format
            MyString fileName;
            is >> fileName;
            MyVector<uint8_t> data = this->readData(is);

            int serializationFileTypeInt = 0;
            is >> serializationFileTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid serialization input");
            }

            SerializationFileType serializationFileType =
                (SerializationFileType)serializationFileTypeInt;

            // creating the file serializer through its factory
            SerializationFileFactory serializationFileFactory;
            return serializationFileFactory.create(
                serializationFileType, fileName, data
            );
        }
        case SerializationType::SerializationConsole: {
            // reading the data and the console format
            MyVector<uint8_t> data = this->readData(is);

            int serializationConsoleTypeInt = 0;
            is >> serializationConsoleTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid serialization input");
            }

            SerializationConsoleType serializationConsoleType =
                (SerializationConsoleType)serializationConsoleTypeInt;

            // creating the console serializer through its factory
            SerializationConsoleFactory serializationConsoleFactory;
            return serializationConsoleFactory.create(
                serializationConsoleType, data
            );
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
