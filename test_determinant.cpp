// test_determinant.cpp - written by Mahmoud Reda
// Tests determinant and the output formatting.
#include <iostream>
#include <string>
#include "../src/Determinant.h"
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

string det(const string& text) {
    Matrix a;
    Complex result;
    if (!parseMatrix(text, a) || !determinant(a, result)) return "ERROR";
    return formatComplex(result);
}

int main() {
    check("Example 4", "15.2",
          det("[1 -2.5;4 5.2]"));
    check("real 3x3", "3",
          det("[2 0 1;1 3 2;1 0 1]"));
    check("zero in first pivot (row swap)", "-1",
          det("[0 1;1 0]"));
    check("complex", "-1+3i",
          det("[1+i 2;3 4-i]"));
    check("singular", "0",
          det("[1 2 3;4 5 6;7 8 9]"));
    check("Example 7: non-square", "ERROR",
          det("[1 -2.5 10;4 5.2 12]"));

    // The formatter
    check("trailing zeros removed", "4", formatFloat(4.0f));
    check("rounds to 4 decimals", "0.3333", formatFloat(1.0f / 3.0f));
    check("no minus zero", "0", formatFloat(-0.000001f));
    check("plus one i", "2+i", formatComplex(Complex(2, 1)));
    check("minus one i", "2-i", formatComplex(Complex(2, -1)));
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
