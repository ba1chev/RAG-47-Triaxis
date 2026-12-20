#include <stdexcept>

#include "src/deserialization/deserialization_console/deserialization_console_csv/DeserializationConsoleCSV.h"
#include "src/deserialization/deserialization_console/deserialization_console_txt/DeserializationConsoleTXT.h"
#include "src/deserialization/deserialization_console/deserialization_console_json/DeserializationConsoleJSON.h"
#include "src/deserialization/deserialization_console/deserialization_console_factory/DeserializationConsoleFactory.h"


DeserializationConsoleBase* DeserializationConsoleFactory::create(DeserializationConsoleType type) const {
    switch (type) {
        case DeserializationConsoleType::DeserializationConsoleCSV: {
            return new DeserializationConsoleCSV();
        }
        case DeserializationConsoleType::DeserializationConsoleJSON: {
            return new DeserializationConsoleJSON();
        }
        case DeserializationConsoleType::DeserializationConsoleTXT: {
            return new DeserializationConsoleTXT();
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
