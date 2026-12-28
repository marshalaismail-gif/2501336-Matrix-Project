// Parser.cpp - written by Omar Ahmed
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>
#include "Parser.h"
using namespace std;

bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// True if the text has nothing but spaces (or nothing at all)
bool isBlank(const string& text) {
    int length = static_cast<int>(text.length());
    for (int i = 0; i < length; i++) {
        if (!isSpaceChar(text[i])) return false;
    }
    return true;
}

// Digits with at most one dot, and at least one digit
bool isPlainNumber(const string& text) {
    int digits = 0;
    int dots = 0;
    int length = static_cast<int>(text.length());
    for (int i = 0; i < length; i++) {
        if (text[i] >= '0' && text[i] <= '9') digits++;
        else if (text[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

// Converts "-2.5" to -2.5. Returns false if the text is not a number.
bool toFloat(const string& text, float& value) {
    string body = text;
    if (body.length() > 0 && (body[0] == '+' || body[0] == '-')) {
        body = body.substr(1);
    }
    if (!isPlainNumber(body)) return false;

    value = static_cast<float>(atof(text.c_str()));
    return isfinite(value);        // reject numbers too big for float
}

// Understands: 3   -2.5   i   -i   4i   3+4i   -2.5-1.5i   1+i
bool parseNumber(const string& text, Complex& value) {
    int length = static_cast<int>(text.length());
    if (length == 0) return false;

    float realPart = 0;
    float imagPart = 0;

    // Case 1: no i at the end, so it is a real number
    if (text[length - 1] != 'i') {
        if (!toFloat(text, realPart)) return false;
        value = Complex(realPart, 0);
        return true;
    }

    // Case 2: it ends with i. Remove the i.
    string body = text.substr(0, length - 1);

    // Find the + or - that separates the two parts (not the first letter)
    int split = 0;
    int bodyLength = static_cast<int>(body.length());
    for (int k = 1; k < bodyLength; k++) {
        if (body[k] == '+' || body[k] == '-') split = k;
    }

    string imagText = body;
    if (split > 0) {
        if (!toFloat(body.substr(0, split), realPart)) return false;
        imagText = body.substr(split);
    }

    // "i" and "+i" mean 1i, "-i" means -1i
    if (imagText == "" || imagText == "+") imagPart = 1;
    else if (imagText == "-") imagPart = -1;
    else if (!toFloat(imagText, imagPart)) return false;

    value = Complex(realPart, imagPart);
    return true;
}

// Reads text like [1 2;3 4]. Returns false if anything is wrong.
bool parseMatrix(const string& text, Matrix& result) {
    // Ignore spaces before [ and after ]
    int start = 0;
    int end = static_cast<int>(text.length()) - 1;
    while (start <= end && isSpaceChar(text[start])) start++;
    while (end >= start && isSpaceChar(text[end])) end--;

    if (end <= start || text[start] != '[' || text[end] != ']') return false;

    vector<vector<Complex>> table;   // all finished rows
    vector<Complex> row;             // the row we are building
    string word = "";                // the number we are building

    for (int i = start + 1; i <= end; i++) {
        char c = text[i];
        bool rowEnds = (c == ';' || i == end);

        if (!rowEnds && !isSpaceChar(c)) {
            word += c;
            continue;
        }

        // A space, ; or the final ] finishes the current number
        if (word != "") {
            Complex value;
            if (!parseNumber(word, value)) return false;
            row.push_back(value);
            word = "";
        }

        // ; or the final ] also finishes the current row
        if (rowEnds) {
            int count = static_cast<int>(row.size());
            if (count == 0 || count > MAX_SIZE) return false;
            if (table.size() > 0 && row.size() != table[0].size()) return false;
            table.push_back(row);
            if (static_cast<int>(table.size()) > MAX_SIZE) return false;
            row.clear();
        }
    }

    int rows = static_cast<int>(table.size());
    int cols = static_cast<int>(table[0].size());
    result.resize(rows, cols);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            result.set(r, c, table[r][c]);
        }
    }
    return true;
}
