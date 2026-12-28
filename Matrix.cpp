#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include "Matrix.h"
#include "Complex.h"
using namespace std;
using std::size_t;

// ===== Error helper =====
// Prints ERROR and ends the program.
static void reportError() {
    cout << "ERROR";
    exit(0);
}

std::size_t Matrix::rows() const {
    return rowCount;
}

std::size_t Matrix::columns() const {
    return columnCount;
}

Matrix::Matrix(size_t rows, size_t columns) : rowCount(rows), columnCount(columns) {
    if (rows < 1 || rows > 100 || columns < 1 || columns > 100) {
        throw std::invalid_argument("Matrix size must be from 1 to 100");
    }
}

Complex& Matrix::at(size_t row, size_t column) {
    if (row < 0 || row >= rowCount || column < 0 || column >= columnCount) {
        throw std::out_of_range("Index out of range");
    }
    return values[row][column];
}

const Complex& Matrix::at(size_t row, size_t column) const {
    if (row < 0 || row >= rowCount || column < 0 || column >= columnCount) {
        throw std::out_of_range("Index out of range");
    }
    return values[row][column];
}

// ===== Addition: A + B =====
// Adds matching elements. Both matrices must have the same size.
Matrix Matrix::operator+(const Matrix& other) const {
    if (rowCount != other.rowCount || columnCount != other.columnCount) {
        reportError();
    }

    Matrix result(rowCount, columnCount);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columnCount; j++) {
            result.values[i][j] = values[i][j] + other.values[i][j];
        }
    }
    return result;
}

// ===== Subtraction: A - B =====
// Subtracts matching elements. Both matrices must have the same size.
Matrix Matrix::operator-(const Matrix& other) const {
    if (rowCount != other.rowCount || columnCount != other.columnCount) {
        reportError();
    }

    Matrix result(rowCount, columnCount);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columnCount; j++) {
            result.values[i][j] = values[i][j] - other.values[i][j];
        }
    }
    return result;
}

// ===== Multiplication: A * B =====
// A's columns must equal B's rows.
// Result (i, j) = row i of A times column j of B.
Matrix Matrix::operator*(const Matrix& M2) const {
    // A's columns must equal B's rows
    if (columnCount != M2.rowCount) {
        throw std::invalid_argument("Matrix dimensions do not match for multiplication");
    }

    Matrix result(rowCount, M2.columnCount);

    for (int i = 0; i < rowCount; i++) {                // each row of A
        for (int j = 0; j < M2.columnCount; j++) {   // each column of B
            Complex sum(0, 0);

            for (int k = 0; k < columnCount; k++) {     // walk along both
                sum = sum + at(i, k) * M2.at(k, j);
            }

            result.at(i, j) = sum;                      // write the element
        }
    }

    return result;
}

// ========= Implementation of division ===========
Matrix Matrix::operator/(const Matrix& M2) const {
    if (M2.rowCount != M2.columnCount) {
        throw std::invalid_argument("Divisor must be a square matrix");
    }
    if (columnCount != M2.rowCount) {
        throw std::invalid_argument("Matrix dimensions do not match for division");
    }

    return (*this) * M2.inverse();
}



//======= Implementation of inverse =========
// squared magnitude |z|^2
static float normSq(const Complex& z) {
    return z.getRe() * z.getRe() + z.getIm() * z.getIm();
}

Matrix Matrix::inverse() const {
    if (rowCount != columnCount) {
        throw std::invalid_argument("Only square matrices can be inverted");
    }

    size_t n = rowCount;
    Matrix work = *this;      // copy of A, so A isn't changed
    Matrix result(n, n);      // starts as the identity
    float largest = 0;

    for (size_t i = 0; i < n; i++) {
        result.at(i, i) = Complex(1, 0);
        for (size_t j = 0; j < n; j++) {
            if (normSq(at(i, j)) > largest) largest = normSq(at(i, j));
        }
    }
    float tolerance = largest * 1e-12f;   // "near zero", relative to A

    for (size_t col = 0; col < n; col++) {
        // 1. find the largest pivot
        size_t pivotRow = col;
        for (size_t r = col + 1; r < n; r++) {
            if (normSq(work.at(r, col)) > normSq(work.at(pivotRow, col))) pivotRow = r;
        }
        if (normSq(work.at(pivotRow, col)) <= tolerance) {
            throw std::domain_error("Matrix is singular");
        }

        // 2. swap it into place
        for (size_t j = 0; j < n; j++) {
            Complex temp = work.at(col, j);
            work.at(col, j) = work.at(pivotRow, j);
            work.at(pivotRow, j) = temp;

            temp = result.at(col, j);
            result.at(col, j) = result.at(pivotRow, j);
            result.at(pivotRow, j) = temp;
        }

        // 3. divide the pivot row by the pivot
        Complex pivot = work.at(col, col);
        for (size_t j = 0; j < n; j++) {
            work.at(col, j) = work.at(col, j) / pivot;
            result.at(col, j) = result.at(col, j) / pivot;
        }

        // 4. clear the column in every other row
        for (size_t r = 0; r < n; r++) {
            if (r == col) continue;
            Complex factor = work.at(r, col);   // save before the row changes
            for (size_t j = 0; j < n; j++) {
                work.at(r, j) = work.at(r, j) - factor * work.at(col, j);
                result.at(r, j) = result.at(r, j) - factor * result.at(col, j);
            }
        }
    }
    return result;
}

// ===== Transpose =====
// Rows become columns: element (i, j) moves to (j, i).
Matrix Matrix::transpose() const {
    Matrix result(columnCount, rowCount);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columnCount; j++) {
            result.values[j][i] = values[i][j];
        }
    }
    return result;
}


// ===== Determinant =====
// Gaussian elimination, then multiply the diagonal.
// Each row swap flips the sign. Requires a square matrix.
Complex Matrix::determinant() const 
{
	int integerrows = static_cast<int>(rowCount);
	if (integerrows == 1) {
		return values[0][0];
	}
	Matrix temp = *this;
	Complex det(1, 0);
	for (int i = 0; i < integerrows; i++)
	{
		if (temp.values[i][i].getRe() == 0 && temp.values[i][i].getIm() == 0)
		{
			int swapRow = -1;
			for (int r = i + 1; r < integerrows; r++)
			{
				if (temp.values[r][i].getRe() != 0 || temp.values[r][i].getIm() != 0)
				{
					swapRow = r;
					break;
				}
			}

			if (swapRow == -1)
			{
				return Complex(0, 0);
			}

			for (int k = i; k < integerrows; k++)
			{
				Complex holder = temp.values[i][k];
				temp.values[i][k] = temp.values[swapRow][k];
				temp.values[swapRow][k] = holder;
			}

			det = det * Complex(-1, 0);
		}

		for (int j = i + 1; j < integerrows; j++)
		{
			Complex factor = temp.values[j][i] / temp.values[i][i];
			for (int k=i ;k< integerrows ; k++ )
			{
				temp.values[j][k] = temp.values[j][k] - (factor * temp.values[i][k]);
			}
		}
		det = det * temp.values[i][i];
	}
	return det;
}

// ===== Power: A ^ n =====
// Repeated multiplication. Works for whole exponents of 1 or more.
Matrix Matrix::power(int exponent) const
{
	int integerexponent =static_cast<int>(exponent);
	Matrix result = *this; 
	for (int i = 1; i < integerexponent; i++)
	{
		result = result * (*this);
	}
	return result;
}

int main()
{
    
}
