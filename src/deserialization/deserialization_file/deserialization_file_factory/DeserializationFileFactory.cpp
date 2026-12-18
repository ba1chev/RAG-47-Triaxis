#include "src/deserialization/deserialization_file/deserialization_file_csv/DeserializationFileCSV.h"
#include "src/deserialization/deserialization_file/deserialization_file_txt/DeserializationFileTXT.h"
#include "src/deserialization/deserialization_file/deserialization_file_json/DeserializationFileJSON.h"
#include "src/deserialization/deserialization_file/deserialization_file_factory/DeserializationFileFactory.h"

#include <stdexcept>


DeserializationFileBase* DeserializationFileFactory::create(DeserializationFileType type,
    const MyString& fileName) const {
    switch (type) {
        case DeserializationFileType::DeserializationFileCSV: {
            return new DeserializationFileCSV(fileName);
        }
        case DeserializationFileType::DeserializationFileJSON: {
            return new DeserializationFileJSON(fileName);
        }
        case DeserializationFileType::DeserializationFileTXT: {
            return new DeserializationFileTXT(fileName);
        }
        default: {
            throw std::runtime_error("Not supported type");
        }
    }
}
