// Formatter.cpp - written by Mahmoud Reda
#include <iomanip>
#include <sstream>
#include <string>
#include "Formatter.h"
using namespace std;

// Up to 4 decimals, without useless zeros: 4.0000 -> 4, 1.7000 -> 1.7
string formatFloat(float value) {
    ostringstream out;
    out << fixed << setprecision(4) << value;
    string text = out.str();

    if (text.find(".") != string::npos) {       // there is a dot
        while (text[text.length() - 1] == '0') {
            text = text.substr(0, text.length() - 1);
        }
        if (text[text.length() - 1] == '.') {
            text = text.substr(0, text.length() - 1);
        }
    }
    if (text == "-0") text = "0";
    return text;
}

// 3, 4i, -i, 3+4i, 1-i
string formatComplex(const Complex& value) {
    string realText = formatFloat(value.getReal());
    string imagText = formatFloat(value.getImag());

    if (imagText == "0") return realText;

    if (imagText == "1") imagText = "i";
    else if (imagText == "-1") imagText = "-i";
    else imagText = imagText + "i";

    if (realText == "0") return imagText;
    if (imagText[0] == '-') return realText + imagText;
    return realText + "+" + imagText;
}

// [1 2;3 4]
string formatMatrix(const Matrix& m) {
    string text = "[";
    for (int r = 0; r < m.getRows(); r++) {
        if (r > 0) text += ";";
        for (int c = 0; c < m.getCols(); c++) {
            if (c > 0) text += " ";
            text += formatComplex(m.get(r, c));
        }
    }
    text += "]";
    return text;
}
