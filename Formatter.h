// Formatter.h - written by Mahmoud Reda
// Turns numbers and matrices back into text.
#pragma once
#include <string>
#include "Matrix.h"

std::string formatFloat(float value);
std::string formatComplex(const Complex& value);
std::string formatMatrix(const Matrix& m);
