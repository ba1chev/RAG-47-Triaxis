#pragma once

#include <iostream>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/serialization/serialization_file/SerializationFileBase.h"


class SerializationFactoryBase {
public:
    virtual SerializationBase* create(SerializationType type,
        std::istream& is) const = 0;
    virtual ~SerializationFactoryBase() = default;
};
