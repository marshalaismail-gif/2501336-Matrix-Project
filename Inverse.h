// Inverse.h - written by Mohamed Mahmoud
#pragma once
#include "Matrix.h"

// result = inverse of a. Returns false if not square or not invertible.
bool inverseMatrix(const Matrix& a, Matrix& result);

// result = a * inverse(b)
bool divideMatrices(const Matrix& a, const Matrix& b, Matrix& result);
