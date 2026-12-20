#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "src/utils/my_vector/MyVector.hpp"


template <class T>
class MyMatrix {
private:
    MyVector<MyVector<T>> data;
    size_t countOfRows = 0;
    size_t countOfCols = 0;

public:
    MyMatrix();
    MyMatrix(const size_t countOfRows, const size_t countOfCols);
    MyMatrix operator + (const MyMatrix& other) const;
    MyMatrix operator - (const MyMatrix& other) const;
    MyMatrix operator * (const MyMatrix& other) const;

    const MyVector<T>& operator [] (const size_t index) const;
    const T& operator () (const size_t row, const size_t col) const;
    T& operator () (const size_t row, const size_t col);

    size_t getCountOfRows() const;
    size_t getCountOfCols() const;
    MyVector<T> getColumn(const size_t index) const;
    MyMatrix transpose() const;

    template <class V>
    friend std::istream& operator >> (std::istream& is, MyMatrix<V>& matrix);

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const MyMatrix<V>& matrix);
};


template <class T>
MyMatrix<T>::MyMatrix() = default;

template <class T>
MyMatrix<T>::MyMatrix(const size_t countOfRows, const size_t countOfCols) {
    if (countOfRows == 0 || countOfCols == 0) {
        return;
    }

    // building every row filled with default values
    MyVector<MyVector<T>> newData(countOfRows);
    for (size_t i = 0; i < countOfRows; i++) {
        MyVector<T> row(countOfCols);
        for (size_t j = 0; j < countOfCols; j++) {
            row.pushBack(T());
        }
        newData.pushBack(std::move(row));
    }

    // committing the rows and dimensions only after all of them were built
    this->data = std::move(newData);
    this->countOfRows = countOfRows;
    this->countOfCols = countOfCols;
}

template <class T>
MyMatrix<T> MyMatrix<T>::operator + (const MyMatrix& other) const {
    if (this->countOfRows != other.countOfRows
        || this->countOfCols != other.countOfCols) {
        throw std::invalid_argument("Matrix dimensions must match");
    }

    MyMatrix result(this->countOfRows, this->countOfCols);
    for (size_t i = 0; i < this->countOfRows; i++) {
        for (size_t j = 0; j < this->countOfCols; j++) {
            result.data[i][j] = this->data[i][j] + other.data[i][j];
        }
    }

    return result;
}

template <class T>
MyMatrix<T> MyMatrix<T>::operator - (const MyMatrix& other) const {
    if (this->countOfRows != other.countOfRows
        || this->countOfCols != other.countOfCols) {
        throw std::invalid_argument("Matrix dimensions must match");
    }

    MyMatrix result(this->countOfRows, this->countOfCols);
    for (size_t i = 0; i < this->countOfRows; i++) {
        for (size_t j = 0; j < this->countOfCols; j++) {
            result.data[i][j] = this->data[i][j] - other.data[i][j];
        }
    }

    return result;
}

template <class T>
MyMatrix<T> MyMatrix<T>::operator * (const MyMatrix& other) const {
    if (this->countOfCols != other.countOfRows) {
        throw std::invalid_argument(
            "Matrix dimensions are not compatible for multiplication");
    }

    MyMatrix result(this->countOfRows, other.countOfCols);
    // computing every cell as the dot product of a row and a column
    for (size_t i = 0; i < this->countOfRows; i++) {
        for (size_t j = 0; j < other.countOfCols; j++) {
            T sum = T();
            for (size_t k = 0; k < this->countOfCols; k++) {
                sum = sum + this->data[i][k] * other.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }

    return result;
}

template <class T>
const MyVector<T>& MyMatrix<T>::operator [] (const size_t index) const {
    if (index >= this->countOfRows) {
        throw std::out_of_range("MyMatrix index out of range");
    }

    return this->data[index];
}

template <class T>
const T& MyMatrix<T>::operator () (const size_t row, const size_t col) const {
    if (row >= this->countOfRows || col >= this->countOfCols) {
        throw std::out_of_range("MyMatrix index out of range");
    }

    return this->data[row][col];
}

template <class T>
T& MyMatrix<T>::operator () (const size_t row, const size_t col) {
    if (row >= this->countOfRows || col >= this->countOfCols) {
        throw std::out_of_range("MyMatrix index out of range");
    }

    return this->data[row][col];
}

template <class T>
size_t MyMatrix<T>::getCountOfRows() const {
    return this->countOfRows;
}

template <class T>
size_t MyMatrix<T>::getCountOfCols() const {
    return this->countOfCols;
}

template <class T>
MyVector<T> MyMatrix<T>::getColumn(const size_t index) const {
    if (index >= this->countOfCols) {
        throw std::out_of_range("MyMatrix index out of range");
    }

    MyVector<T> column(this->countOfRows);
    for (size_t i = 0; i < this->countOfRows; i++) {
        column.pushBack(this->data[i][index]);
    }

    return column;
}

template <class T>
MyMatrix<T> MyMatrix<T>::transpose() const {
    MyMatrix result(this->countOfCols, this->countOfRows);
    for (size_t i = 0; i < this->countOfRows; i++) {
        for (size_t j = 0; j < this->countOfCols; j++) {
            result.data[j][i] = this->data[i][j];
        }
    }

    return result;
}

template <class V>
std::istream& operator >> (std::istream& is, MyMatrix<V>& matrix) {
    // reading the dimensions followed by the cells row by row
    size_t countOfRows = 0;
    size_t countOfCols = 0;
    if (!(is >> countOfRows >> countOfCols)) {
        return is;
    }

    MyMatrix<V> result(countOfRows, countOfCols);
    for (size_t i = 0; i < result.countOfRows; i++) {
        for (size_t j = 0; j < result.countOfCols; j++) {
            if (!(is >> result.data[i][j])) {
                return is;
            }
        }
    }

    // replacing the matrix only when every cell was read
    matrix = std::move(result);
    return is;
}

template <class V>
std::ostream& operator << (std::ostream& os, const MyMatrix<V>& matrix) {
    // writing the dimensions and then every row on its own line
    os << matrix.countOfRows << ' ' << matrix.countOfCols;
    for (size_t i = 0; i < matrix.countOfRows; i++) {
        os << std::endl;
        for (size_t j = 0; j < matrix.countOfCols; j++) {
            if (j > 0) {
                os << ' ';
            }
            os << matrix.data[i][j];
        }
    }

    return os;
}
