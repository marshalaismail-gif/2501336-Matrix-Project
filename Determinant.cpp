// Determinant.cpp - written by Mahmoud Reda
// Gaussian elimination: make everything under the diagonal zero,
// then multiply the numbers on the diagonal.
#include "Determinant.h"

bool determinant(const Matrix& a, Complex& result) {
    if (!a.isSquare()) return false;

    Matrix work = a;              // a copy we are allowed to change
    int n = work.getRows();
    Complex det(1, 0);

    for (int col = 0; col < n; col++) {
        int pivot = work.findPivotRow(col);

        // A pivot a million times smaller than its column is rounding noise
        if (work.get(pivot, col).magnitude() <= 0.000001f * a.largestInColumn(col)) {
            result = Complex(0, 0);
            return true;
        }

        if (pivot != col) {
            work.swapRows(pivot, col);
            det = det.multiply(Complex(-1, 0));   // a swap flips the sign
        }

        det = det.multiply(work.get(col, col));

        for (int r = col + 1; r < n; r++) {
            Complex factor = work.get(r, col).divide(work.get(col, col));
            for (int c = col; c < n; c++) {
                Complex part = factor.multiply(work.get(col, c));
                work.set(r, c, work.get(r, c).subtract(part));
            }
        }
    }

    result = det;
    return true;
}
