#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>


template <class T>
class MyVector {
private:
    T* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

    void free();
    void copyFrom(const MyVector& other);
    void resize(const size_t newCapacity);
    void moveTo(MyVector&& other) noexcept;
    void ensureCapacityForOneMore();

public:
    MyVector();
    explicit MyVector(const size_t capacity);
    MyVector(const MyVector& other);
    MyVector(MyVector&& other) noexcept;
    MyVector& operator = (const MyVector& other);
    MyVector& operator = (MyVector&& other) noexcept;
    ~MyVector();

    void pushBack(const T& element);
    void pushBack(T&& element);
    void popBack();
    void clear();
    bool isEmpty() const;

    const T& operator [] (const size_t index) const;
    T& operator [] (const size_t index);

    const T* getData() const;
    size_t getSize() const;
    size_t getCapacity() const;

    template <class V>
    friend std::istream& operator >> (std::istream& is, MyVector<V>& vector);

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const MyVector<V>& vector);
};


template <class T>
void MyVector<T>::free() {
    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

template <class T>
void MyVector<T>::copyFrom(const MyVector& other) {
    if (other.data == nullptr) {
        this->data = nullptr;
        this->size = 0;
        this->capacity = 0;
        return;
    }

    // copying into a new buffer and freeing it if an element copy throws
    T* newData = new T[other.capacity];
    try {
        for (size_t i = 0; i < other.size; i++) {
            newData[i] = other.data[i];
        }
    } catch (...) {
        delete[] newData;
        throw;
    }

    this->data = newData;
    this->size = other.size;
    this->capacity = other.capacity;
}

template <class T>
void MyVector<T>::resize(const size_t newCapacity) {
    if (newCapacity <= this->capacity) {
        throw std::runtime_error(
            "New capacity must be greater than the current one");
    }

    // moving the elements into the bigger buffer and freeing it if a move throws
    T* newData = new T[newCapacity]{};
    try {
        for (size_t i = 0; i < this->size; i++) {
            newData[i] = std::move(this->data[i]);
        }
    } catch (...) {
        delete[] newData;
        throw;
    }

    delete[] this->data;
    this->data = newData;
    this->capacity = newCapacity;
}

template <class T>
void MyVector<T>::moveTo(MyVector&& other) noexcept {
    this->size = other.size;
    this->capacity = other.capacity;
    this->data = other.data;

    other.size = 0;
    other.capacity = 0;
    other.data = nullptr;
}

template <class T>
void MyVector<T>::ensureCapacityForOneMore() {
    // doubling the capacity and starting with 8
    if (this->size == this->capacity) {
        this->resize(this->capacity == 0 ? 8 : this->capacity * 2);
    }
}

template <class T>
MyVector<T>::MyVector() = default;

template <class T>
MyVector<T>::MyVector(const size_t capacity) {
    if (capacity == 0) {
        return;
    }

    // reserving the capacity without adding elements
    this->data = new T[capacity];
    this->capacity = capacity;
}

template <class T>
MyVector<T>::MyVector(const MyVector& other) {
    this->copyFrom(other);
}

template <class T>
MyVector<T>::MyVector(MyVector&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
MyVector<T>& MyVector<T>::operator = (const MyVector& other) {
    if (this != &other) {
        // copying first so a failed copy leaves the current vector intact
        MyVector copy(other);
        this->free();
        this->moveTo(std::move(copy));
    }

    return *this;
}

template <class T>
MyVector<T>& MyVector<T>::operator = (MyVector&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
MyVector<T>::~MyVector() {
    this->free();
}

template <class T>
void MyVector<T>::pushBack(const T& element) {
    // copying the element before growing in case it lives inside this vector
    T copy(element);
    this->ensureCapacityForOneMore();
    this->data[this->size] = std::move(copy);
    this->size += 1;
}

template <class T>
void MyVector<T>::pushBack(T&& element) {
    // moving the element out before growing in case it lives inside this vector
    T moved(std::move(element));
    this->ensureCapacityForOneMore();
    this->data[this->size] = std::move(moved);
    this->size += 1;
}

template <class T>
void MyVector<T>::popBack() {
    if (this->size == 0) {
        throw std::out_of_range("popBack on an empty MyVector");
    }

    this->size -= 1;
    // resetting the removed slot so it releases its resources
    this->data[this->size] = T();
}

template <class T>
void MyVector<T>::clear() {
    // resetting every slot but keeping the capacity
    for (size_t i = 0; i < this->size; i++) {
        this->data[i] = T();
    }
    this->size = 0;
}

template <class T>
bool MyVector<T>::isEmpty() const {
    return this->size == 0;
}

template <class T>
const T& MyVector<T>::operator [] (const size_t index) const {
    if (index >= this->size) {
        throw std::out_of_range("MyVector index out of range");
    }

    return this->data[index];
}

template <class T>
T& MyVector<T>::operator [] (const size_t index) {
    if (index >= this->size) {
        throw std::out_of_range("MyVector index out of range");
    }

    return this->data[index];
}

template <class T>
const T* MyVector<T>::getData() const {
    return this->data;
}

template <class T>
size_t MyVector<T>::getSize() const {
    return this->size;
}

template <class T>
size_t MyVector<T>::getCapacity() const {
    return this->capacity;
}

template <class V>
std::istream& operator >> (std::istream& is, MyVector<V>& vector) {
    // reading the count of elements followed by the elements
    size_t count = 0;
    if (!(is >> count)) {
        return is;
    }

    MyVector<V> result(count);
    for (size_t i = 0; i < count; i++) {
        V element;
        if (!(is >> element)) {
            return is;
        }
        result.pushBack(std::move(element));
    }

    // replacing the vector only when every element was read
    vector = std::move(result);
    return is;
}

template <class V>
std::ostream& operator << (std::ostream& os, const MyVector<V>& vector) {
    // writing the count followed by the space separated elements
    os << vector.size;
    for (size_t i = 0; i < vector.size; i++) {
        os << ' ' << vector.data[i];
    }

    return os;
}
