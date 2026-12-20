#include "src/serialization/serialization_console/serialization_console_csv/SerializationConsoleCSV.h"
#include "src/serialization/serialization_console/serialization_console_txt/SerializationConsoleTXT.h"
#include "src/serialization/serialization_console/serialization_console_json/SerializationConsoleJSON.h"
#include "src/serialization/serialization_console/serialization_console_factory/SerializationConsoleFactory.h"

#include <stdexcept>


SerializationConsoleBase* SerializationConsoleFactory::create(SerializationConsoleType type,
    const MyVector<uint8_t>& data) const {
    switch (type) {
        case SerializationConsoleType::SerializationConsoleCSV: {
            return new SerializationConsoleCSV(data);
        }
        case SerializationConsoleType::SerializationConsoleJSON: {
            return new SerializationConsoleJSON(data);
        }
        case SerializationConsoleType::SerializationConsoleTXT: {
            return new SerializationConsoleTXT(data);
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
