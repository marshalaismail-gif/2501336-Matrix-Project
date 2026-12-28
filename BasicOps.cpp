// BasicOps.cpp - written by Mohamed Sayed
#include "BasicOps.h"

bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;

    result.resize(a.getRows(), a.getCols());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            result.set(r, c, a.get(r, c).add(b.get(r, c)));
        }
    }
    return true;
}

bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getRows() != b.getRows() || a.getCols() != b.getCols()) return false;

    result.resize(a.getRows(), a.getCols());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            result.set(r, c, a.get(r, c).subtract(b.get(r, c)));
        }
    }
    return true;
}

void transposeMatrix(const Matrix& a, Matrix& result) {
    result.resize(a.getCols(), a.getRows());   // sizes are swapped
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < a.getCols(); c++) {
            result.set(c, r, a.get(r, c));
        }
    }
}
