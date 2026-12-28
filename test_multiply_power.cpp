// Multiplication and Power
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

// Multiplication
Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows) error();
    Matrix result(a.rows, b.cols);
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            // Row i of a times column j of b.
            Complex sum;
            for (int k = 0; k < a.cols; k++) {
                Complex product = a.cell[i][k].mul(b.cell[k][j]);
                sum = sum.add(product);
            }
            result.cell[i][j] = sum;
        }
    }
    return result;
}

Matrix power(Matrix base, int n) {
    if (base.rows != base.cols || n < 1) error();
    Matrix result(base.rows, base.cols);
    for (int i = 0; i < base.rows; i++) result.cell[i][i] = Complex(1);

    // For an odd exponent, keep one copy of the base.
    // Squaring the base then halves the remaining exponent.
    while (n > 0) {
        if (n % 2 == 1) result = multiply(result, base);
        n /= 2;
        if (n > 0) base = multiply(base, base);
    }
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
    Matrix a(2, 2), expected(2, 2);
    a.cell[0][0] = Complex(1);
    a.cell[0][1] = Complex(-2.5f);
    a.cell[1][0] = Complex(4);
    a.cell[1][1] = Complex(5.2f);
    expected.cell[0][0] = Complex(-9);
    expected.cell[0][1] = Complex(-15.5f);
    expected.cell[1][0] = Complex(24.8f);
    expected.cell[1][1] = Complex(17.04f);
    check("A * A", equalMatrix(multiply(a, a), expected));
    check("Power 2", equalMatrix(power(a, 2), expected));
    Matrix z(1, 1), answer(1, 1);
    z.cell[0][0] = Complex(0, 1);
    answer.cell[0][0] = Complex(0, -1);
    check("i to power 7", equalMatrix(power(z, 7), answer));

    check("Power 1", equalMatrix(power(a, 1), a));
    return failures;
}
