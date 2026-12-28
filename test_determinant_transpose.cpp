// Determinant and Transpose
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

// Choose the largest available pivot in this column.
int pivotRow(const Matrix& a, int col) {
    int best = col;
    for (int r = col + 1; r < a.rows; r++)
        if (a.cell[r][col].size() > a.cell[best][col].size()) best = r;
    return best;
}

void swapRows(Matrix& a, int i, int j) {
    for (int k = 0; k < a.cols; k++)
        swap(a.cell[i][k], a.cell[j][k]);
}

// Row subtraction may leave a small rounding error instead of zero.
Complex difference(Complex x, Complex y) {
    Complex d = x.sub(y);
    if (d.size() <= 0.000001f * max(x.size(), y.size())) return Complex();
    return d;
}

// Determinant and transpose
Matrix transpose(const Matrix& a) {
    Matrix result(a.cols, a.rows);
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            result.cell[j][i] = a.cell[i][j];
    return result;
}

Complex determinant(Matrix a) {
    if (a.rows != a.cols) error();
    Complex result(1);
    for (int k = 0; k < a.rows; k++) {
        int p = pivotRow(a, k);
        if (a.cell[p][k].size() == 0) return Complex();
        if (p != k) {
            swapRows(a, p, k);
            result = result.mul(Complex(-1));  // a row swap changes the sign
        }
        Complex pivot = a.cell[k][k];
        result = result.mul(pivot);
        // Clear the entries below the pivot.
        for (int i = k + 1; i < a.rows; i++) {
            Complex factor = a.cell[i][k].div(pivot);
            a.cell[i][k] = Complex();
            for (int j = k + 1; j < a.cols; j++)
                a.cell[i][j] = difference(a.cell[i][j], factor.mul(a.cell[k][j]));
        }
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
    Matrix a(2, 2);
    a.cell[0][1] = Complex(0, 1);
    a.cell[1][0] = Complex(2);
    a.cell[1][1] = Complex(3);
    check("Row swap", same(determinant(a), Complex(0, -2)));
    Matrix b(1, 2), t(2, 1);
    b.cell[0][0] = t.cell[0][0] = Complex(1, -2);
    b.cell[0][1] = t.cell[1][0] = Complex(3);
    check("Transpose", equalMatrix(transpose(b), t));
    a.cell[0][1] = Complex();
    check("Singular", same(determinant(a), Complex()));

    check("Transpose twice", equalMatrix(transpose(t), b));
    return failures;
}
