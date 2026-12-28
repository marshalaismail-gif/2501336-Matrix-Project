// test_inverse.cpp - written by Mohamed Mahmoud
// Tests inverse and divide.
#include <iostream>
#include <string>
#include "../src/Formatter.h"
#include "../src/Inverse.h"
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

string inverse(const string& text) {
    Matrix a, result;
    if (!parseMatrix(text, a) || !inverseMatrix(a, result)) return "ERROR";
    return formatMatrix(result);
}

string divideText(const string& first, const string& second) {
    Matrix a, b, result;
    if (!parseMatrix(first, a) || !parseMatrix(second, b)) return "ERROR";
    if (!divideMatrices(a, b, result)) return "ERROR";
    return formatMatrix(result);
}

int main() {
    check("Example 5", "[0.3421 0.1645;-0.2632 0.0658]",
          inverse("[1 -2.5;4 5.2]"));
    check("needs a row swap", "[0 1;1 0]",
          inverse("[0 1;1 0]"));
    check("complex inverse", "[-i 0;0 0.5]",
          inverse("[i 0;0 2]"));
    check("singular", "ERROR",
          inverse("[1 2;2 4]"));
    check("non-square", "ERROR",
          inverse("[1 2 3]"));
    check("real divide", "[2 3;1 4]",
          divideText("[4 6;2 8]", "[2 0;0 2]"));
    check("complex divide", "[2 2]",
          divideText("[2i 4]", "[i 0;0 2]"));
    check("divide by singular", "ERROR",
          divideText("[1 2;3 4]", "[1 2;2 4]"));
    check("divide, wrong sizes", "ERROR",
          divideText("[1 2 3]", "[1 0;0 1]"));
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
