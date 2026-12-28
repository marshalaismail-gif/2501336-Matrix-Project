// Complex.h - written by Ahmed Ismail
// One complex number: real + imag*i
#pragma once

class Complex {
private:
    float real;   // the normal part
    float imag;   // the number in front of i

public:
    Complex();                    // makes 0
    Complex(float r, float i);    // makes r + i*i

    float getReal() const;
    float getImag() const;

    Complex add(const Complex& other) const;
    Complex subtract(const Complex& other) const;
    Complex multiply(const Complex& other) const;
    Complex divide(const Complex& other) const;   // other must not be 0

    float magnitude() const;      // distance from zero (its "size")
};
