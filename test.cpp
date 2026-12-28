#include <iostream>
#include <string>
#include "Complex.h"
#include "Matrix.h"

#define main matrix_application_main
#include "main.cpp"
#undef main

void Matrix::printMatrix() const {
    std::cout << "[";
    for (std::size_t i = 0; i < rows(); ++i) {
        for (std::size_t j = 0; j < columns(); ++j) {
            if (j > 0) std::cout << " ";
            at(i, j).printComplex();
        }
        if (i + 1 < rows()) std::cout << ";";
    }
    std::cout << "]";
}

namespace {

int passed = 0;
int failed = 0;

void report(bool ok, const std::string& name) {
    if (ok) {
        ++passed;
        std::cout << "PASS | " << name << std::endl;
    } else {
        ++failed;
        std::cout << "FAIL | " << name << std::endl;
    }
}

bool testParseComplex(const std::string& input,
                      float expectedReal,
                      float expectedImaginary) {
    try {
        Complex value = parseComplex(input);
        return value.getRe() == expectedReal &&
               value.getIm() == expectedImaginary;
    } catch (...) {
        return false;
    }
}

bool testParseMatrix(const std::string& input,
                     int expectedRows,
                     int expectedColumns) {
    try {
        Matrix value = parseMatrix(input);
        return static_cast<int>(value.rows()) == expectedRows &&
               static_cast<int>(value.columns()) == expectedColumns;
    } catch (...) {
        return false;
    }
}

} // namespace

int main() {
    report(testParseComplex("5", 5.0f, 0.0f), "parseComplex real");
    report(testParseComplex("i", 0.0f, 1.0f), "parseComplex i");
    report(testParseComplex("-i", 0.0f, -1.0f), "parseComplex -i");
    report(testParseComplex("+i", 0.0f, 1.0f), "parseComplex +i");
    report(testParseComplex("1+2i", 1.0f, 2.0f), "parseComplex positive imaginary");
    report(testParseComplex("1-2i", 1.0f, -2.0f), "parseComplex negative imaginary");
    report(testParseComplex("3I", 0.0f, 3.0f), "parseComplex uppercase I");
    report(testParseComplex("1+2I", 1.0f, 2.0f), "parseComplex mixed uppercase");

    report(testParseMatrix("[1 2;3 4]", 2, 2), "parseMatrix square");
    report(testParseMatrix("[1 2 3]", 1, 3), "parseMatrix rectangular");
    report(testParseMatrix("[i -i;+2i -2i]", 2, 2), "parseMatrix complex entries");
    report(testParseMatrix("  [7.5 -2.25;8i 3+4i]  ", 2, 2), "parseMatrix whitespace");

    std::cout << "SUMMARY: " << passed + failed << " cases, "
              << passed << " passed, " << failed << " failed" << std::endl;

    return failed == 0 ? 0 : 1;
}
