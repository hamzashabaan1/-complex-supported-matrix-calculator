#ifndef COMPLEX_H
#define COMPLEX_H

class Complex {
private:
    float re;
    float im;

public:
    Complex(float rePart = 0.0, float imPart = 0.0);

    float getRe() const;
    float getIm() const;
    float magnitude() const;
    void setRe(float rePart);
    void setIm(float imPart);

//dont know why the last const
    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    void printComplex() const;
    Complex operator/(const Complex& other) const; //dont know if we need it
};

#endif
