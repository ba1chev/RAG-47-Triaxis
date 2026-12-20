#include <stdexcept>

#include "src/deserialization/deserialization_factory/DeserializationFactory.h"
#include "src/deserialization/deserialization_file/deserialization_file_factory/DeserializationFileFactory.h"
#include "src/deserialization/deserialization_console/deserialization_console_factory/DeserializationConsoleFactory.h"


DeserializationBase* DeserializationFactory::create(DeserializationType type,
    std::istream& is) const {
    switch (type) {
        case DeserializationType::DeserializationFile: {
            // reading the file name and the file format
            MyString fileName;
            int deserializationFileTypeInt = 0;
            is >> fileName >> deserializationFileTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid deserialization input");
            }

            DeserializationFileType deserializationFileType =
                (DeserializationFileType)deserializationFileTypeInt;

            // creating the file deserializer through its factory
            DeserializationFileFactory deserializationFileFactory;
            return deserializationFileFactory.create(
                deserializationFileType, fileName
            );
        }
        case DeserializationType::DeserializationConsole: {
            // reading the console format
            int deserializationConsoleTypeInt = 0;
            is >> deserializationConsoleTypeInt;
            if (!is) {
                throw std::runtime_error("Invalid deserialization input");
            }

            DeserializationConsoleType deserializationConsoleType =
                (DeserializationConsoleType)deserializationConsoleTypeInt;

            // creating the console deserializer through its factory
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
