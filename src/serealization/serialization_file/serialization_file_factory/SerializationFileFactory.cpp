#include "src/serealization/serialization_file/serialization_file_csv/SerializationFileCSV.h"
#include "src/serealization/serialization_file/serialization_file_txt/SerializationFileTXT.h"
#include "src/serealization/serialization_file/serialization_file_json/SerializationFileJSON.h"
#include "src/serealization/serialization_file/serialization_file_factory/SerializationFileFactory.h"

#include <stdexcept>


SerializationFileBase* SerializationFileFactory::create(SerializationFileType type,
    const MyString& fileName, const MyVector<uint8_t>& data) const {
    switch (type) {
        case SerializationFileType::SerializationFileCSV: {
            return new SerializationFileCSV(fileName, data);
            break;
        }
        case SerializationFileType::SerializationFileJSON: {
            return new SerializationFileJSON(fileName, data);
            break;
        }
        case SerializationFileType::SerializationFileTXT: {
            return new SerializationFileTXT(fileName, data);
            break;
        }    
        default: {
            throw std::runtime_error("Not supported type");
        }       
    }
}