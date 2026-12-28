// Addition and Subtraction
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

// Addition and subtraction
Matrix add(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) error();
    Matrix result(a.rows, a.cols);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            result.cell[i][j] = a.cell[i][j].add(b.cell[i][j]);
    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) error();
    Matrix result(a.rows, a.cols);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            result.cell[i][j] = a.cell[i][j].sub(b.cell[i][j]);
    return result;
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

bool same(Complex a, Complex b) {
    return a.sub(b).size() < 0.0001f;
}

bool equalMatrix(const Matrix& a, const Matrix& b) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            if (!same(a.cell[i][j], b.cell[i][j])) return false;
    return true;
}

int main() {
    Matrix a(1, 3), b(1, 3), sum(1, 3), diff(1, 3);
    a.cell[0][0] = Complex(1, 2);
    a.cell[0][1] = Complex(-3);
    a.cell[0][2] = Complex(0, -1);
    b.cell[0][0] = Complex(2, -1);
    b.cell[0][1] = Complex(1.5f);
    b.cell[0][2] = Complex(0, 1);
    sum.cell[0][0] = Complex(3, 1);
    sum.cell[0][1] = Complex(-1.5f);
    diff.cell[0][0] = Complex(-1, 3);
    diff.cell[0][1] = Complex(-4.5f);
    diff.cell[0][2] = Complex(0, -2);
    check("Addition", equalMatrix(add(a, b), sum));
    check("Subtraction", equalMatrix(subtract(a, b), diff));
    check("A - A", equalMatrix(subtract(a, a), Matrix(1, 3)));

    Matrix zero(1, 3);
    check("A + 0", equalMatrix(add(a, zero), a));
    return failures;
}
