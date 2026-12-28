// main.cpp - written by Ahmed Ismail
// Reads a matrix, an operator, maybe a second input, then prints the answer.
#include <cmath>
#include <iostream>
#include <string>
#include "BasicOps.h"
#include "Determinant.h"
#include "Formatter.h"
#include "Inverse.h"
#include "MultiplyPower.h"
#include "Parser.h"
using namespace std;

int main() {
    string line;
    Matrix A;
    Matrix B;
    Matrix result;

    // 1. First matrix
    if (!getline(cin, line) || !parseMatrix(line, A)) {
        cout << "ERROR" << endl;
        return 0;
    }

    // 2. Operator, then whatever is left on the same line
    char op;
    if (!(cin >> op)) {
        cout << "ERROR" << endl;
        return 0;
    }
    string rest = "";
    getline(cin, rest);

    // 3. These operators need a second input
    bool needsSecond = (op == '+' || op == '-' || op == '*' ||
                        op == '/' || op == '^');
    if (needsSecond && isBlank(rest)) {
        cin >> ws;              // it is on a following line
        getline(cin, rest);
    }
    // T, D and I must have nothing after them
    if (!needsSecond && !isBlank(rest)) {
        cout << "ERROR" << endl;
        return 0;
    }

    // 4. Do the operation
    bool ok = false;
    Complex det;
    int power = 0;

    switch (op) {
    case '+':
        ok = parseMatrix(rest, B) && addMatrices(A, B, result);
        break;
    case '-':
        ok = parseMatrix(rest, B) && subtractMatrices(A, B, result);
        break;
    case '*':
        ok = parseMatrix(rest, B) && multiplyMatrices(A, B, result);
        break;
    case '/':
        ok = parseMatrix(rest, B) && divideMatrices(A, B, result);
        break;
    case '^':
        ok = parsePower(rest, power) && powerMatrix(A, power, result);
        break;
    case 'T':
        transposeMatrix(A, result);
        ok = true;
        break;
    case 'D':
        ok = determinant(A, det) && isfinite(det.getReal()) &&
             isfinite(det.getImag());
        break;
    case 'I':
        ok = inverseMatrix(A, result);
        break;
    default:
        ok = false;             // unknown operator
    }

    // 5. Print the answer
    if (!ok || !result.isFinite()) cout << "ERROR" << endl;
    else if (op == 'D') cout << formatComplex(det) << endl;
    else cout << formatMatrix(result) << endl;

    return 0;
}
