#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>


template <class T>
class MyHeterogeneousVector {
private:
    T** data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

    void free();
    void copyFrom(const MyHeterogeneousVector& other);
    void resize(const size_t newCapacity);
    void moveTo(MyHeterogeneousVector&& other) noexcept;
    void ensureCapacityForOneMore();

public:
    MyHeterogeneousVector();
    explicit MyHeterogeneousVector(const size_t capacity);
    MyHeterogeneousVector(const MyHeterogeneousVector& other);
    MyHeterogeneousVector(MyHeterogeneousVector&& other) noexcept;
    MyHeterogeneousVector& operator = (const MyHeterogeneousVector& other);
    MyHeterogeneousVector& operator = (MyHeterogeneousVector&& other) noexcept;
    ~MyHeterogeneousVector();

    void pushBack(const T& element);
    void pushBack(T* element);
    void popBack();
    void clear();
    bool isEmpty() const;

    const T& operator [] (const size_t index) const;
    T& operator [] (const size_t index);

    const T* const* getData() const;
    size_t getSize() const;
    size_t getCapacity() const;

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const MyHeterogeneousVector<V>& vector);
};


template <class T>
void MyHeterogeneousVector<T>::free() {
    // deleting every owned element before the array of pointers
    for (size_t i = 0; i < this->size; i++) {
        delete this->data[i];
    }

    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

template <class T>
void MyHeterogeneousVector<T>::copyFrom(const MyHeterogeneousVector& other) {
    if (other.data == nullptr) {
        this->data = nullptr;
        this->size = 0;
        this->capacity = 0;
        return;
    }

    // cloning every element so the copy owns its own objects
    T** newData = new T*[other.capacity]{};
    size_t copied = 0;
    try {
        for (; copied < other.size; copied++) {
            newData[copied] = other.data[copied]->clone();
        }
    } catch (...) {
        // deleting the clones made so far when a clone throws
        for (size_t i = 0; i < copied; i++) {
            delete newData[i];
        }
        delete[] newData;
        throw;
    }

    this->data = newData;
    this->size = other.size;
    this->capacity = other.capacity;
}

template <class T>
void MyHeterogeneousVector<T>::resize(const size_t newCapacity) {
    if (newCapacity <= this->capacity) {
        throw std::runtime_error(
            "New capacity must be greater than the current one");
    }

    // moving only the pointers so the elements themselves are not copied
    T** newData = new T*[newCapacity]{};
    for (size_t i = 0; i < this->size; i++) {
        newData[i] = this->data[i];
        this->data[i] = nullptr;
    }

    delete[] this->data;
    this->data = newData;
    this->capacity = newCapacity;
}

template <class T>
void MyHeterogeneousVector<T>::moveTo(MyHeterogeneousVector&& other) noexcept {
    this->size = other.size;
    this->capacity = other.capacity;
    this->data = other.data;

    other.size = 0;
    other.capacity = 0;
    other.data = nullptr;
}

template <class T>
void MyHeterogeneousVector<T>::ensureCapacityForOneMore() {
    // doubling the capacity and starting with 8
    if (this->size == this->capacity) {
        this->resize(this->capacity == 0 ? 8 : this->capacity * 2);
    }
}

template <class T>
MyHeterogeneousVector<T>::MyHeterogeneousVector() = default;

template <class T>
MyHeterogeneousVector<T>::MyHeterogeneousVector(const size_t capacity) {
    if (capacity == 0) {
        return;
    }

    this->data = new T*[capacity]{};
    this->capacity = capacity;
}

template <class T>
MyHeterogeneousVector<T>::MyHeterogeneousVector(const MyHeterogeneousVector& other) {
    this->copyFrom(other);
}

template <class T>
MyHeterogeneousVector<T>::MyHeterogeneousVector(MyHeterogeneousVector&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
MyHeterogeneousVector<T>& MyHeterogeneousVector<T>::operator = (const MyHeterogeneousVector& other) {
    if (this != &other) {
        // copying first so a failed clone leaves the current vector intact
        MyHeterogeneousVector copy(other);
        this->free();
        this->moveTo(std::move(copy));
    }

    return *this;
}

template <class T>
MyHeterogeneousVector<T>& MyHeterogeneousVector<T>::operator = (MyHeterogeneousVector&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
MyHeterogeneousVector<T>::~MyHeterogeneousVector() {
    this->free();
}

template <class T>
void MyHeterogeneousVector<T>::pushBack(const T& element) {
    // cloning the element so the vector owns its copy
    this->pushBack(element.clone());
}

template <class T>
void MyHeterogeneousVector<T>::pushBack(T* element) {
    if (element == nullptr) {
        throw std::invalid_argument("Cannot push a null element");
    }

    // deleting the element on failure because the vector already took ownership of it
    try {
        this->ensureCapacityForOneMore();
    } catch (...) {
        delete element;
        throw;
    }

    this->data[this->size] = element;
    this->size += 1;
}

template <class T>
void MyHeterogeneousVector<T>::popBack() {
    if (this->size == 0) {
        throw std::out_of_range("popBack on an empty MyHeterogeneousVector");
    }

    this->size -= 1;
    delete this->data[this->size];
    this->data[this->size] = nullptr;
}

template <class T>
void MyHeterogeneousVector<T>::clear() {
    for (size_t i = 0; i < this->size; i++) {
        delete this->data[i];
        this->data[i] = nullptr;
    }

    this->size = 0;
}

template <class T>
bool MyHeterogeneousVector<T>::isEmpty() const {
    return this->size == 0;
}

template <class T>
const T& MyHeterogeneousVector<T>::operator [] (const size_t index) const {
    if (index >= this->size) {
        throw std::out_of_range("MyHeterogeneousVector index out of range");
    }

    return *this->data[index];
}

template <class T>
T& MyHeterogeneousVector<T>::operator [] (const size_t index) {
    if (index >= this->size) {
        throw std::out_of_range("MyHeterogeneousVector index out of range");
    }

    return *this->data[index];
}

template <class T>
const T* const* MyHeterogeneousVector<T>::getData() const {
    return this->data;
}

template <class T>
size_t MyHeterogeneousVector<T>::getSize() const {
    return this->size;
}

template <class T>
size_t MyHeterogeneousVector<T>::getCapacity() const {
    return this->capacity;
}

template <class V>
std::ostream& operator << (std::ostream& os, const MyHeterogeneousVector<V>& vector) {
    // writing the count followed by the space separated elements
    os << vector.size;
    for (size_t i = 0; i < vector.size; i++) {
        os << ' ' << *vector.data[i];
    }

    return os;
}
