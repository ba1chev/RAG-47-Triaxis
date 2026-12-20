#pragma once

#include <cstddef>
#include <iostream>


class MyString {
private:
    char* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

    void free();
    void copyFrom(const MyString& other);
    void resize(const size_t newCapacity);
    void moveTo(MyString&& other) noexcept;

public:
    MyString();
    MyString(const char* data);
    MyString(const MyString& other);
    MyString(MyString&& other) noexcept;
    MyString& operator = (const MyString& other);
    MyString& operator = (MyString&& other) noexcept;
    MyString& operator += (const MyString& other);
    ~MyString();

    const char& operator [] (const size_t index) const;
    char& operator [] (const size_t index);

    const char* getData() const;
    size_t getSize() const;
    size_t getHash() const;

    friend std::istream& operator >> (std::istream& is, MyString& str);
    friend std::ostream& operator << (std::ostream& os, const MyString& str);
};

MyString operator + (const MyString& left, const MyString& right);
bool operator == (const MyString& left, const MyString& right);
bool operator != (const MyString& left, const MyString& right);
bool operator > (const MyString& left, const MyString& right);
bool operator >= (const MyString& left, const MyString& right);
bool operator < (const MyString& left, const MyString& right);
bool operator <= (const MyString& left, const MyString& right);
