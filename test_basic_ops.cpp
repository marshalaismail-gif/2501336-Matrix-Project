// test_basic_ops.cpp - written by Mohamed Sayed
// Tests class Matrix, add, subtract and transpose.
#include <iostream>
#include <string>
#include "../src/BasicOps.h"
#include "../src/Formatter.h"
#include "../src/Parser.h"
using namespace std;

int passed = 0;
int total = 0;

void check(const string& name, const string& expected, const string& actual) {
    total++;
    cout << name << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    if (expected == actual) {
        cout << "  PASS" << endl;
        passed++;
    } else {
        cout << "  FAIL" << endl;
    }
}

// Runs one operation on two texts and returns the printed answer
string run(const string& first, char op, const string& second) {
    Matrix a, b, result;
    if (!parseMatrix(first, a)) return "ERROR";
    if (op == 'T') {
        transposeMatrix(a, result);
        return formatMatrix(result);
    }
    if (!parseMatrix(second, b)) return "ERROR";
    bool ok = false;
    if (op == '+') ok = addMatrices(a, b, result);
    if (op == '-') ok = subtractMatrices(a, b, result);
    if (!ok) return "ERROR";
    return formatMatrix(result);
}

int main() {
    check("Example 3: transpose", "[1 4;-2.5 5.2]",
          run("[1 -2.5;4 5.2]", 'T', ""));
    check("real add", "[6 8;10 12]",
          run("[1 2;3 4]", '+', "[5 6;7 8]"));
    check("complex add", "[2 2+i]",
          run("[1+i 2]", '+', "[1-i i]"));
    check("complex subtract", "[2+3i i]",
          run("[3+4i 1]", '-', "[1+i 1-i]"));
    check("complex transpose 2x3", "[1+i 4;2 5-2i;3 6]",
          run("[1+i 2 3;4 5-2i 6]", 'T', ""));
    check("add, different sizes", "ERROR",
          run("[1 2]", '+', "[1;2]"));
    check("subtract, different sizes", "ERROR",
          run("[1 2;3 4]", '-', "[1 2]"));
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
