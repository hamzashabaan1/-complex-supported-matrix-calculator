#include "Complex.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

using namespace std;

Complex::Complex(float rePart, float imPart)
    : re(rePart), im(imPart) {}

float Complex::getRe() const {
    return re;
}

float Complex::getIm() const {
    return im;
}

float Complex::magnitude() const {
    return hypot(re, im);
}


void Complex::setRe(float rePart) {
    re = rePart;
}

void Complex::setIm(float imPart) {
    im = imPart;
}
void Complex::printComplex() const {
    if (im == 0) { cout << re; return; }
    if (re != 0) cout << re << (im > 0 ? "+" : "");
    cout << im << "i";
}


Complex Complex::operator+(const Complex& other) const {
    return Complex(re + other.re, im + other.im);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(re - other.re, im - other.im);
}

// (a+bi)(c+di)= ac + adi + bci + bdi^2
//   Real part= (ac-bd) -> re * other.re - im * other.im
//   Imaginary part= (ad+bc) -> re * other.im + im * other.re

Complex Complex::operator*(const Complex& other) const {
    return Complex(re * other.re - im * other.im,
                   re * other.im + im * other.re);
}

Complex Complex::operator/(const Complex& other) const {
    if (other.re == 0.0 && other.im == 0.0) {
        throw domain_error("Division by zero complex number");
    }

    if (abs(other.re) >= abs(other.im)) {
        const float ratio = other.im / other.re;
        const float denominator = other.re + other.im * ratio;
        return Complex((re + im * ratio) / denominator,
                       (im - re * ratio) / denominator);
    }

    const float ratio = other.re / other.im;
    const float denominator = other.im + other.re * ratio;
    return Complex((re * ratio + im) / denominator,
                   (im * ratio - re) / denominator);
}
