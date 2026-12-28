// Parser.h - written by Omar Ahmed
// Turns the text the user types into numbers and matrices.
#pragma once
#include <string>
#include "Matrix.h"

bool isSpaceChar(char c);
bool isBlank(const std::string& text);
bool isPlainNumber(const std::string& text);            // like 12 or 2.5
bool toFloat(const std::string& text, float& value);    // may start with + or -
bool parseNumber(const std::string& text, Complex& value);
bool parseMatrix(const std::string& text, Matrix& result);
