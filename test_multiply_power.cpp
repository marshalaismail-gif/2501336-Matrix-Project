// test_multiply_power.cpp - written by Noureldin Mohamed
// Tests multiply and power.
#include <iostream>
#include <string>
#include "../src/Formatter.h"
#include "../src/MultiplyPower.h"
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

string multiply(const string& first, const string& second) {
    Matrix a, b, result;
    if (!parseMatrix(first, a) || !parseMatrix(second, b)) return "ERROR";
    if (!multiplyMatrices(a, b, result)) return "ERROR";
    return formatMatrix(result);
}

string power(const string& first, const string& exponent) {
    Matrix a, result;
    int p = 0;
    if (!parseMatrix(first, a) || !parsePower(exponent, p)) return "ERROR";
    if (!powerMatrix(a, p, result)) return "ERROR";
    return formatMatrix(result);
}

int main() {
    check("real multiply", "[19 22;43 50]",
          multiply("[1 2;3 4]", "[5 6;7 8]"));
    check("complex multiply", "[2+2i]",
          multiply("[1+i 2]", "[1-i;i]"));
    check("Example 8: wrong sizes", "ERROR",
          multiply("[1 -2.5 3;4 5.25 6;7 8 9.12]", "[3 4.2 10.2;12 -1 0]"));
    check("Example 2: power 2", "[-9 -15.5;24.8 17.04]",
          power("[1 -2.5;4 5.2]", "2"));
    check("power 10", "[1 10;0 1]",
          power("[1 1;0 1]", "10"));
    check("complex power", "[-1 0;0 -1]",
          power("[i 0;0 i]", "2"));
    check("power 0", "ERROR",
          power("[1 2;3 4]", "0"));
    check("negative power", "ERROR",
          power("[1 2;3 4]", "-2"));
    check("decimal power", "ERROR",
          power("[1 2;3 4]", "2.5"));
    check("non-square power", "ERROR",
          power("[1 2 3]", "2"));
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
