#include "src/serealization/serialization_file/SerializationFileBase.h"


SerializationType SerializationFileBase::getType() const {
    return SerializationType::SerializationFile;
}