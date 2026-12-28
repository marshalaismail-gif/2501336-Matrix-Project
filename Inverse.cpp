// Inverse.cpp - written by Mohamed Mahmoud
// Gauss-Jordan: write [A | I], change A into I, and I becomes A inverse.
#include <cmath>
#include "Inverse.h"
#include "MultiplyPower.h"

bool inverseMatrix(const Matrix& a, Matrix& result) {
    if (!a.isSquare()) return false;

    int n = a.getRows();
    Matrix work = a;          // left side, will become I
    Matrix inv;
    inv.setIdentity(n);       // right side, will become the inverse

    for (int col = 0; col < n; col++) {
        int pivot = work.findPivotRow(col);

        // No usable pivot means the matrix has no inverse
        if (work.get(pivot, col).magnitude() <= 0.000001f * a.largestInColumn(col)) {
            return false;
        }

        work.swapRows(pivot, col);
        inv.swapRows(pivot, col);

        // Step 1: divide the pivot row so the pivot becomes 1
        Complex p = work.get(col, col);
        for (int c = 0; c < n; c++) {
            work.set(col, c, work.get(col, c).divide(p));
            inv.set(col, c, inv.get(col, c).divide(p));
        }

        // Step 2: make every other number in this column 0
        for (int r = 0; r < n; r++) {
            if (r == col) continue;
            Complex factor = work.get(r, col);
            for (int c = 0; c < n; c++) {
                Complex workPart = factor.multiply(work.get(col, c));
                Complex invPart = factor.multiply(inv.get(col, c));
                work.set(r, c, work.get(r, c).subtract(workPart));
                inv.set(r, c, inv.get(r, c).subtract(invPart));
            }
        }
    }

    result = inv;
    return true;
}

bool divideMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    Matrix bInverse;
    if (!inverseMatrix(b, bInverse)) return false;
    return multiplyMatrices(a, bInverse, result);
}
