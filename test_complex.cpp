// test_complex.cpp - written by Ahmed Ismail
// Tests the class Complex.
#include <iostream>
#include <string>
#include "../src/Complex.h"
#include "../src/Formatter.h"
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

int main() {
    Complex a(3, 4);
    Complex b(1, -2);
    Complex two(2, 0);
    Complex three(3, 0);

    check("real add 2+3", "5",
          formatComplex(two.add(three)));
    check("add (3+4i)+(1-2i)", "4+2i",
          formatComplex(a.add(b)));
    check("subtract (3+4i)-(1-2i)", "2+6i",
          formatComplex(a.subtract(b)));
    check("multiply (3+4i)(1-2i)", "11-2i",
          formatComplex(a.multiply(b)));
    check("divide (3+4i)/(1-2i)", "-1+2i",
          formatComplex(a.divide(b)));
    check("i times i", "-1",
          formatComplex(Complex(0, 1).multiply(Complex(0, 1))));
    check("magnitude of 3+4i", "5", formatFloat(a.magnitude()));
    cout << endl << "Passed " << passed << " of " << total << endl;
    return 0;
}
