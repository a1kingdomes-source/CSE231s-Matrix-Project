// Input, Parsing & Formatting
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <climits>
using namespace std;

const int LIMIT = 100;

void error() {
    cout << "ERROR";
    exit(0);
}

// Complex numbers
class Complex {
private:
    float real;
    float img;
public:
    Complex() {
        real = 0;
        img = 0;
    }

    Complex(float r, float i = 0) {
        real = r;
        img = i;
    }

    float get_real() const { return real; }
    float get_img() const { return img; }

    float size() const {
        return hypot(real, img);  // magnitude
    }

    Complex add(Complex b) const {
        return Complex(real + b.real, img + b.img);
    }

    Complex sub(Complex b) const {
        return Complex(real - b.real, img - b.img);
    }

    Complex mul(Complex b) const {
        return Complex(real * b.real - img * b.img,
                       real * b.img + img * b.real);
    }

    Complex div(Complex b) const {
        // Scale the divisor first so we don't square a very large or small value.
        float scale = max(fabs(b.real), fabs(b.img));
        if (scale == 0) error();
        float x = b.real / scale, y = b.img / scale;
        float d = x * x + y * y;
        float a = real / scale, c = img / scale;
        return Complex((a * x + c * y) / d, (c * x - a * y) / d);
    }
};

// Only the first rows by cols entries are used.
class Matrix {
public:
    int rows, cols;
    Complex cell[LIMIT][LIMIT];

    Matrix(int r = 0, int c = 0) {
        rows = r;
        cols = c;
    }
};

// Input and output
string readLine() {
    string line;
    if (!getline(cin, line)) error();
    int start = 0, end = (int)line.length();
    while (start < end && isspace((unsigned char)line[start])) start++;
    while (end > start && isspace((unsigned char)line[end - 1])) end--;
    return line.substr(start, end - start);
}

float readReal(string s) {
    // Validate the whole string before converting it to a float.
    int digits = 0, dots = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] == '.') dots++;
        else if (i != 0 || (s[i] != '+' && s[i] != '-')) error();
    }
    if (digits == 0 || dots > 1) error();
    float value = strtof(s.c_str(), NULL);
    if (!isfinite(value)) error();
    return value;
}

Complex readNumber(string s) {
    if (s.empty()) error();
    if (s.back() != 'i') return Complex(readReal(s));

    s.pop_back();  // remove the final i
    float real = 0;
    for (int i = 1; i < (int)s.length(); i++) {
        if (s[i] == '+' || s[i] == '-') {
            real = readReal(s.substr(0, i));
            s = s.substr(i);
            break;
        }
    }
    if (s.empty() || s == "+") s = "1";
    if (s == "-") s = "-1";
    return Complex(real, readReal(s));
}

Matrix readMatrix(string s) {
    if (s.length() < 3 || s.front() != '[' || s.back() != ']') error();
    Matrix a;
    int start = 1;
    for (int i = 1; i < (int)s.length(); i++) {
        if (s[i] != ';' && i != (int)s.length() - 1) continue;
        if (a.rows == LIMIT) error();

        istringstream row(s.substr(start, i - start));
        string item;
        int count = 0;
        while (row >> item) {
            if (count == LIMIT) error();
            a.cell[a.rows][count] = readNumber(item);
            count++;
        }
        if (count == 0) error();
        if (a.rows == 0) a.cols = count;
        if (count != a.cols) error();
        a.rows++;
        start = i + 1;
    }
    return a;
}

int readPower(string s) {
    int n = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') error();
        int digit = s[i] - '0';
        // Check the next digit before multiplying by 10.
        if (n > (INT_MAX - digit) / 10) error();
        n = 10 * n + digit;
    }
    if (n == 0) error();
    return n;
}

string decimal(float x) {
    if (!isfinite(x)) error();
    if (x == 0) return "0";
    ostringstream out;
    int places = 4;
    float value = fabs(x);
    // Keep significant digits when four places would hide a small number.
    while (value < 0.01f) {
        places++;
        value *= 10;
    }
    out << fixed << setprecision(places) << x;
    string s = out.str();
    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
    return s;
}

string numberText(Complex z) {
    string r = decimal(z.get_real()), i = decimal(z.get_img());
    if (i == "0") return r;
    if (i == "1") i = "";
    if (i == "-1") i = "-";
    if (r == "0") return i + "i";
    if (z.get_img() > 0) r += "+";
    return r + i + "i";
}

string matrixText(const Matrix& a) {
    string result = "[";
    for (int i = 0; i < a.rows; i++) {
        if (i > 0) result += ";";
        for (int j = 0; j < a.cols; j++) {
            if (j > 0) result += " ";
            result += numberText(a.cell[i][j]);
        }
    }
    return result + "]";
}

// Sample tests
int failures = 0;
void check(string title, bool ok) {
    cout << title << "  ";
    if (ok) cout << "PASS" << endl;
    else {
        cout << "FAIL" << endl;
        failures++;
    }
}

int main() {
    Matrix a = readMatrix("[1 -2.5;4 5.2]");
    check("Matrix", matrixText(a) == "[1 -2.5;4 5.2]");
    Matrix b = readMatrix("[3+4i -i;2i 0]");
    check("Complex input", b.rows == 2 && b.cols == 2 &&
          b.cell[0][0].get_real() == 3 && b.cell[0][0].get_img() == 4 &&
          b.cell[0][1].get_img() == -1 && b.cell[1][0].get_img() == 2 &&
          matrixText(b) == "[3+4i -i;2i 0]");
    check("Power input", readPower("00012") == 12);
    check("Small value", decimal(0.00001f) == "0.00001");

    check("Negative i", numberText(readNumber("-i")) == "-i");
    return failures;
}
