// BasicOps.h - written by Mohamed Sayed
#pragma once
#include "Matrix.h"

// result = a + b. Returns false if the sizes are different.
bool addMatrices(const Matrix& a, const Matrix& b, Matrix& result);

// result = a - b. Returns false if the sizes are different.
bool subtractMatrices(const Matrix& a, const Matrix& b, Matrix& result);

// result = a with rows and columns swapped.
void transposeMatrix(const Matrix& a, Matrix& result);
