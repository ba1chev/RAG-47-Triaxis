#include "src/deserialization/deserialization_factory/DeserializationFactory.h"
#include "src/deserialization/deserialization_file/deserialization_file_factory/DeserializationFileFactory.h"
#include "src/deserialization/deserialization_console/deserialization_console_factory/DeserializationConsoleFactory.h"

#include <stdexcept>


DeserializationBase* DeserializationFactory::create(DeserializationType type,
    std::istream& is) const {
    switch (type) {
        case DeserializationType::DeserializationFile: {
            MyString fileName;
            int deserializationFileTypeInt = 0;
            is >> fileName >> deserializationFileTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid deserialization input");
            }

            DeserializationFileType deserializationFileType =
                (DeserializationFileType)deserializationFileTypeInt;

            DeserializationFileFactory deserializationFileFactory;
            return deserializationFileFactory.create(
                deserializationFileType, fileName
            );
        }
        case DeserializationType::DeserializationConsole: {
            int deserializationConsoleTypeInt = 0;
            is >> deserializationConsoleTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid deserialization input");
            }

            DeserializationConsoleType deserializationConsoleType =
                (DeserializationConsoleType)deserializationConsoleTypeInt;

            DeserializationConsoleFactory deserializationConsoleFactory;
            return deserializationConsoleFactory.create(
                deserializationConsoleType
            );
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
