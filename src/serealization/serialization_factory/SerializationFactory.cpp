#include "src/serealization/serialization_factory/SerializationFactory.h"
#include "src/serealization/serialization_file/serialization_file_factory/SerializationFileFactory.h"

#include <cstdint>
#include <stdexcept>


SerializationBase* SerializationFactory::create(SerializationType type,
    std::istream& is) const {
    switch (type) {
        case SerializationType::SerializationFile: {
            MyString fileName;
            MyVector<uint8_t> data;
            size_t dataSize = 0;
            is >> fileName >> dataSize;

            for (size_t i = 0; i < dataSize && is; i++) {
                unsigned int byte = 0;
                is >> byte;
                if (byte > UINT8_MAX) {
                    throw std::runtime_error("Byte value out of range");
                }
                data.pushBack((uint8_t)byte);
            }

            int serializationFileTypeInt = 0;
            is >> serializationFileTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid serialization input");
            }

            SerializationFileType serializationFileType =
                (SerializationFileType)serializationFileTypeInt;

            SerializationFileFactory serializationFileFactory;
            return serializationFileFactory.create(
                serializationFileType, fileName, data
            );
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
