// MultiplyPower.cpp - written by Noureldin Mohamed
#include <string>
#include "MultiplyPower.h"
using namespace std;

bool multiplyMatrices(const Matrix& a, const Matrix& b, Matrix& result) {
    if (a.getCols() != b.getRows()) return false;

    result.resize(a.getRows(), b.getCols());
    for (int r = 0; r < a.getRows(); r++) {
        for (int c = 0; c < b.getCols(); c++) {
            // row r of a "dot" column c of b
            Complex sum;
            for (int k = 0; k < a.getCols(); k++) {
                sum = sum.add(a.get(r, k).multiply(b.get(k, c)));
            }
            result.set(r, c, sum);
        }
    }
    return true;
}

bool parsePower(const string& text, int& power) {
    // Keep only the characters that are not spaces at both ends
    int start = 0;
    int end = static_cast<int>(text.length()) - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' ||
                            text[start] == '\r')) start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' ||
                            text[end] == '\r')) end--;

    int length = end - start + 1;
    if (length <= 0 || length > 9) return false;   // empty or far too big

    power = 0;
    for (int i = start; i <= end; i++) {
        if (text[i] < '0' || text[i] > '9') return false;   // no - or .
        power = power * 10 + (text[i] - '0');
    }
    return power > 0;
}

// Fast power: A^10 = A^8 * A^2, so we square instead of multiplying 10 times
bool powerMatrix(const Matrix& a, int power, Matrix& result) {
    if (!a.isSquare() || power <= 0) return false;

    Matrix answer;
    answer.setIdentity(a.getRows());   // like starting from the number 1
    Matrix base = a;                   // A, then A^2, A^4, A^8 ...
    Matrix temp;

    while (power > 0) {
        if (power % 2 == 1) {
            multiplyMatrices(answer, base, temp);
            answer = temp;
        }
        power = power / 2;
        if (power > 0) {
            multiplyMatrices(base, base, temp);
            base = temp;
        }
    }
    result = answer;
    return true;
}
