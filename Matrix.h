// Matrix.h - written by Mohamed Sayed
// A table of complex numbers with up to 100 rows and 100 columns.
#pragma once
#include <vector>
#include "Complex.h"

const int MAX_SIZE = 100;

class Matrix {
private:
    std::vector<std::vector<Complex>> data;   // data[row][column]
    int rows;
    int cols;

public:
    Matrix();                  // empty 0 x 0 matrix
    Matrix(int r, int c);      // r x c matrix full of zeros

    void resize(int r, int c);
    int getRows() const;
    int getCols() const;
    Complex get(int r, int c) const;
    void set(int r, int c, const Complex& value);

    bool isSquare() const;
    bool isFinite() const;               // false if a number became too big
    void setIdentity(int n);             // 1s on the diagonal, 0s elsewhere
    void swapRows(int r1, int r2);
    int findPivotRow(int col) const;     // best row for elimination
    float largestInColumn(int col) const;
};
