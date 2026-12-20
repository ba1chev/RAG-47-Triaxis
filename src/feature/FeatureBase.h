#pragma once

#include <cstddef>

#include "src/utils/my_string/MyString.h"
#include "src/utils/my_vector/MyVector.hpp"
#include "src/utils/my_matrix/MyMatrix.hpp"
#include "src/feature/FeatureType.h"


class FeatureBase {
protected:
    void validate(const MyVector<MyString>& questions) const;
    virtual void learn(const MyVector<MyString>& questions) = 0;

public:
    void fit(const MyVector<MyString>& questions);
    virtual MyVector<double> transform(const MyString& question) const = 0;
    MyMatrix<double> transformAll(const MyVector<MyString>& questions) const;
    virtual size_t getCountOfFeatures() const = 0;

    virtual FeatureType getType() const = 0;
    virtual FeatureBase* clone() const = 0;
    virtual ~FeatureBase() = default;
};
