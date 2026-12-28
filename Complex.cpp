// Complex.cpp - written by Ahmed Ismail
#include <cmath>
#include "Complex.h"
using namespace std;

// Default constructor: the number 0
Complex::Complex() {
    real = 0;
    imag = 0;
}

// Constructor with parameters: r + i*i
Complex::Complex(float r, float i) {
    real = r;
    imag = i;
}

float Complex::getReal() const {
    return real;
}

float Complex::getImag() const {
    return imag;
}

// (a + bi) + (c + di) = (a + c) + (b + d)i
Complex Complex::add(const Complex& other) const {
    return Complex(real + other.real, imag + other.imag);
}

// (a + bi) - (c + di) = (a - c) + (b - d)i
Complex Complex::subtract(const Complex& other) const {
    return Complex(real - other.real, imag - other.imag);
}

// (a + bi)(c + di) = (ac - bd) + (ad + bc)i     because i*i = -1
Complex Complex::multiply(const Complex& other) const {
    float r = real * other.real - imag * other.imag;
    float i = real * other.imag + imag * other.real;
    return Complex(r, i);
}

// (a + bi)/(c + di) = [(ac + bd) + (bc - ad)i] / (c*c + d*d)
Complex Complex::divide(const Complex& other) const {
    float bottom = other.real * other.real + other.imag * other.imag;
    float r = (real * other.real + imag * other.imag) / bottom;
    float i = (imag * other.real - real * other.imag) / bottom;
    return Complex(r, i);
}

// Pythagoras: sqrt(real^2 + imag^2)
float Complex::magnitude() const {
    return hypot(real, imag);
}
