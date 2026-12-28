#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Complex.h"
#include "Matrix.h"


// TO RUN IT PASTE  g++ -std=c++17 main.cpp Complex.cpp Matrix.cpp -o main


using namespace std;

 void errorExit() {
    cout << "ERROR" << endl;
    exit(0);
}

void require(bool condition) {
    if (!condition) errorExit();
}

float toNumber(const string& text) {
    stringstream ss(text);
    float value = 0;
    require(ss >> value && ss.peek() == EOF);
    return value;
}

// Accepts "a", "a+bi", "a-bi", "bi", "-bi", "i" and "-i"
Complex parseComplex(const string& compInput) {

    require(!compInput.empty()); // throws err if the whole input is embty (the user pressed enter without typing the matrix)

    if (compInput.back() != 'i' && compInput.back() != 'I') //checks wether the input is purly Real
        {
            Complex result(toNumber(compInput), 0);
            return result;
        }

    string body = compInput.substr(0, compInput.size() - 1);   // drop the i

    // find the + or - that starts the imaginary part 
    size_t split = body.find_last_of("+-"); //shearchs for '+' and '-'

    if (split == string::npos) split = 0; //

    float re = split > 0 ? toNumber(body.substr(0, split)) : 0;
    string imText = body.substr(split);

    if (imText.empty() || imText == "+") return Complex(re, 1);
    if (imText == "-") return Complex(re, -1);
    return Complex(re, toNumber(imText));
}

// Parses "[1 2;3 4]"
Matrix parseMatrix(string s) {
    const char* spaces = " \t\r\n\v\f"; // (ai generated) to check for all the whiteSpaces chars 
    s.erase(0, s.find_first_not_of(spaces));
    s.erase(s.find_last_not_of(spaces) + 1);
    require(s.size() >= 3 && s.front() == '[' && s.back() == ']'); //[a b]

    s = s.substr(1, s.size() - 2);
    require(s.back() != ';');   // getline  silently ignore it

    vector<vector<Complex>> data;
    stringstream rows(s);
    for (string line; getline(rows, line, ';');) {
        stringstream items(line);
        vector<Complex> row;
        for (string item; items >> item;) row.push_back(parseComplex(item));

        require(!row.empty() && row.size() <= 100);
        require(data.empty() || row.size() == data[0].size());
        data.push_back(row);
    }
    require(data.size() <= 100);

    Matrix M(data.size(), data[0].size());
    for (int i = 0; i < M.rows(); i++)
        for (int j = 0; j < M.columns(); j++)
            M.at(i, j) = data[i][j];
    return M;
}




int main() {
    string line, op;
    require(bool(getline(cin, line)));
    Matrix A = parseMatrix(line);
    require(bool(cin >> op));

    const bool square = A.rows() == A.columns();

    try {
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            getline(cin >> ws, line);
            Matrix B = parseMatrix(line);

            if (op == "+" || op == "-")
                require(A.rows() == B.rows() && A.columns() == B.columns());
            else
                require(A.columns() == B.rows() && (op == "*" || B.rows() == B.columns()));

            if (op == "+") (A + B).printMatrix();
            else if (op == "*") (A * B).printMatrix();
            else if (op == "-") (A - B).printMatrix();
            else if (op =="/") (A / B).printMatrix();
        }
        else if (op == "T") {
            A.transpose().printMatrix();
        }
        else if (op == "I") {
            require(square);
            A.inverse().printMatrix();
        }
        else if (op == "D") {
            require(square);
            Complex d = A.determinant();
            d.printComplex();
            cout << endl;
        }
        else if (op == "^") {
            string text;
            require(square && cin >> text);
            stringstream ss(text);
            int power = 0;
            require(ss >> power && ss.eof() && power > 0);
            A.power(power).printMatrix();
        }
        else errorExit();
    } catch (...) {
        errorExit();   // e.g. singular matrix(has no inverse)
    }
}
