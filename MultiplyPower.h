// MultiplyPower.h - written by Noureldin Mohamed
#pragma once
#include <string>
#include "Matrix.h"

// result = a * b. Needs columns of a == rows of b.
bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result);

// Reads the exponent. Only positive whole numbers are accepted.
bool parsePower(const std::string& text, int& power);

// result = a * a * ... * a (power times). Needs a square matrix.
bool powerMatrix(const Matrix& a, int power, Matrix& result);
