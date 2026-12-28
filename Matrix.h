#ifndef MATRIX_H
#define MATRIX_H

#include "Complex.h"
#include <cstddef>
using namespace std;

class Matrix {
private:
    size_t rowCount;
    size_t columnCount;
    Complex values[100][100];

public:
    Matrix(size_t rows = 100, size_t columns = 100);

    size_t rows() const;
    size_t columns() const;

    Complex& at(size_t row, size_t column);
    const Complex& at(size_t row, size_t column) const;

    Complex determinant() const;
    Matrix inverse() const;
    Matrix transpose() const;
    Matrix power(int exponent) const;
    void printMatrix() const;

    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator/(const Matrix& other) const;
};

#endif