// test_parser.cpp - written by Omar Ahmed
// Tests reading numbers and matrices.
#include <iostream>
#include <string>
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

// Parses the text and prints it back, or returns ERROR
string show(const string& text) {
    Matrix m;
    if (!parseMatrix(text, m)) return "ERROR";
    return formatMatrix(m);
}

int main() {
    check("real matrix", "[10 2.13 3;-5 0 4;16.5 1 8]",
          show("[10 2.13 3;-5 0 4;16.5 1 8]"));
    check("pure imaginary", "[i -i i 4i -2.5i]",
          show("[i -i +i 4i -2.5i]"));
    check("full complex", "[3+4i -2.5-1.5i 1+i 1-i 0]",
          show("[3+4i -2.5-1.5i 1+i 1-i 0+0i]"));
    check("Example 6: uneven rows", "ERROR",
          show("[1 -2.5 10;4 5.2]"));
    check("missing bracket", "ERROR",
          show("[1 2;3 4"));
    check("empty matrix", "ERROR",
          show("[]"));
    check("empty row", "ERROR",
          show("[1 2;]"));
    check("letter in matrix", "ERROR",
          show("[1 a]"));
    check("j instead of i", "ERROR",
          show("[3+4j]"));
    check("space inside a number", "ERROR",
          show("[3 + 4i]"));
    check("comma", "ERROR",
          show("[1,2]"));

    // Size limit: 100 columns is allowed, 101 is not
    string big = "[";
    for (int k = 0; k < 100; k++) big += "1 ";
    Matrix m;
    check("100 columns", "accepted",
          parseMatrix(big + "]", m) ? "accepted" : "ERROR");
    check("101 columns", "ERROR",
          parseMatrix(big + "1]", m) ? "accepted" : "ERROR");
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
