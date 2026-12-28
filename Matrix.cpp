// Matrix.cpp - written by Mohamed Sayed
#include <cmath>
#include "Matrix.h"
using namespace std;

Matrix::Matrix() {
    rows = 0;
    cols = 0;
}

Matrix::Matrix(int r, int c) {
    resize(r, c);
}

// Change the size and fill every place with zero
void Matrix::resize(int r, int c) {
    rows = r;
    cols = c;
    data = vector<vector<Complex>>(r, vector<Complex>(c));
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

Complex Matrix::get(int r, int c) const {
    return data[r][c];
}

void Matrix::set(int r, int c, const Complex& value) {
    data[r][c] = value;
}

bool Matrix::isSquare() const {
    return rows == cols;
}

// Very large results turn into "infinity"; we detect that here
bool Matrix::isFinite() const {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (!isfinite(data[r][c].getReal())) return false;
            if (!isfinite(data[r][c].getImag())) return false;
        }
    }
    return true;
}

void Matrix::setIdentity(int n) {
    resize(n, n);
    for (int i = 0; i < n; i++) {
        data[i][i] = Complex(1, 0);
    }
}

void Matrix::swapRows(int r1, int r2) {
    for (int c = 0; c < cols; c++) {
        Complex temp = data[r1][c];
        data[r1][c] = data[r2][c];
        data[r2][c] = temp;
    }
}

// Look at column col, from row col downwards.
// Return the row that holds the biggest number.
int Matrix::findPivotRow(int col) const {
    int best = col;
    for (int r = col + 1; r < rows; r++) {
        if (data[r][col].magnitude() > data[best][col].magnitude()) {
            best = r;
        }
    }
    return best;
}

// Size of the biggest number in one column
float Matrix::largestInColumn(int col) const {
    float largest = 0;
    for (int r = 0; r < rows; r++) {
        if (data[r][col].magnitude() > largest) {
            largest = data[r][col].magnitude();
        }
    }
    return largest;
}
