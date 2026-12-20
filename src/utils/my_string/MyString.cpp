#include <cctype>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <utility>

#include "src/utils/my_string/MyString.h"


void MyString::free() {
    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

void MyString::copyFrom(const MyString& other) {
    if (other.data == nullptr) {
        this->data = nullptr;
        this->size = 0;
        this->capacity = 0;
        return;
    }

    // copying the characters and setting the terminator explicitly
    char* newData = new char[other.capacity];
    std::strncpy(newData, other.data, other.size);
    newData[other.size] = '\0';

    this->data = newData;
    this->size = other.size;
    this->capacity = other.capacity;
}

void MyString::resize(const size_t newCapacity) {
    if (newCapacity <= this->capacity) {
        throw std::runtime_error(
            "New capacity must be greater than the current one");
    }

    // copying first so a failed allocation leaves the old data intact
    char* newData = new char[newCapacity];
    if (this->data != nullptr) {
        std::strncpy(newData, this->data, this->size);
    }
    newData[this->size] = '\0';

    delete[] this->data;
    this->data = newData;
    this->capacity = newCapacity;
}

void MyString::moveTo(MyString&& other) noexcept {
    this->size = other.size;
    this->capacity = other.capacity;
    this->data = other.data;

    other.size = 0;
    other.capacity = 0;
    other.data = nullptr;
}

MyString::MyString() = default;

MyString::MyString(const char* data) {
    if (data == nullptr) {
        return;
    }

    // allocating one extra character for the terminator
    const size_t length = std::strlen(data);
    this->data = new char[length + 1];
    std::strncpy(this->data, data, length);
    this->data[length] = '\0';
    this->size = length;
    this->capacity = length + 1;
}

MyString::MyString(const MyString& other) {
    this->copyFrom(other);
}

MyString::MyString(MyString&& other) noexcept {
    this->moveTo(std::move(other));
}

MyString& MyString::operator = (const MyString& other) {
    if (this != &other) {
        // copying first so a failed allocation leaves the current string intact
        MyString copy(other);
        this->free();
        this->moveTo(std::move(copy));
    }

    return *this;
}

MyString& MyString::operator = (MyString&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

MyString& MyString::operator += (const MyString& other) {
    const size_t appendSize = other.size;
    if (appendSize == 0) {
        return *this;
    }

    // growing to double the capacity or to the required size including the terminator
    const size_t required = this->size + appendSize + 1;
    if (required > this->capacity) {
        const size_t doubled = this->capacity * 2;
        this->resize(doubled > required ? doubled : required);
    }

    // appending the characters and terminating the result
    std::strncpy(this->data + this->size, other.data, appendSize);
    this->size += appendSize;
    this->data[this->size] = '\0';
    return *this;
}

MyString::~MyString() {
    this->free();
}

const char& MyString::operator [] (const size_t index) const {
    if (index >= this->size) {
        throw std::out_of_range("MyString index out of range");
    }

    return this->data[index];
}

char& MyString::operator [] (const size_t index) {
    if (index >= this->size) {
        throw std::out_of_range("MyString index out of range");
    }

    return this->data[index];
}

const char* MyString::getData() const {
    return this->data != nullptr ? this->data : "";
}

size_t MyString::getSize() const {
    return this->size;
}

size_t MyString::getHash() const {
    // hashing with 64-bit FNV-1a using its offset basis and prime
    uint64_t hash = 14695981039346656037ULL;
    for (size_t i = 0; i < this->size; i++) {
        hash ^= (unsigned char)this->data[i];
        hash *= 1099511628211ULL;
    }

    return (size_t)hash;
}

std::istream& operator >> (std::istream& is, MyString& str) {
    // skipping leading whitespace and stopping on a bad stream
    std::istream::sentry sentry(is);
    if (!sentry) {
        return is;
    }

    // reading characters until whitespace or end of input and doubling the buffer when it is full
    MyString result;
    int ch = is.peek();
    while (ch != std::char_traits<char>::eof()
           && !std::isspace(static_cast<unsigned char>(ch))) {
        if (result.size + 1 >= result.capacity) {
            result.resize(result.capacity == 0 ? 16 : result.capacity * 2);
        }
        result.data[result.size++] = static_cast<char>(is.get());
        ch = is.peek();
    }

    // marking the end of input and failing when no characters were read
    if (ch == std::char_traits<char>::eof()) {
        is.setstate(std::ios::eofbit);
    }
    if (result.size == 0) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // terminating the result and replacing the string only on success
    result.data[result.size] = '\0';
    str = std::move(result);
    return is;
}

std::ostream& operator << (std::ostream& os, const MyString& str) {
    return os << str.getData();
}

MyString operator + (const MyString& left, const MyString& right) {
    MyString result(left);
    result += right;
    return result;
}

bool operator == (const MyString& left, const MyString& right) {
    // comparing through getData so a string without a buffer compares as empty
    return std::strcmp(left.getData(), right.getData()) == 0;
}

bool operator != (const MyString& left, const MyString& right) {
    return !(left == right);
}

bool operator > (const MyString& left, const MyString& right) {
    return std::strcmp(left.getData(), right.getData()) > 0;
}

bool operator >= (const MyString& left, const MyString& right) {
    return !(left < right);
}

bool operator < (const MyString& left, const MyString& right) {
    return std::strcmp(left.getData(), right.getData()) < 0;
}

bool operator <= (const MyString& left, const MyString& right) {
    return !(left > right);
}
