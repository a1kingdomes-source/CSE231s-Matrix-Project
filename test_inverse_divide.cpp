// Inverse and Division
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

// Inverse and division
Matrix inverse(Matrix a) {
    if (a.rows != a.cols) error();
    int n = a.rows;
    // Start with [A | I] and finish with [I | inverse of A].
    Matrix right(n, n);
    for (int i = 0; i < n; i++) right.cell[i][i] = Complex(1);

    for (int k = 0; k < n; k++) {
        int p = pivotRow(a, k);
        if (a.cell[p][k].size() == 0) error();
        swapRows(a, k, p);
        swapRows(right, k, p);

        // Use row k to clear the other entries in column k.
        Complex pivot = a.cell[k][k];
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            Complex factor = a.cell[i][k].div(pivot);
            for (int j = 0; j < n; j++) {
                a.cell[i][j] = difference(a.cell[i][j], factor.mul(a.cell[k][j]));
                right.cell[i][j] = difference(right.cell[i][j], factor.mul(right.cell[k][j]));
            }
            a.cell[i][k] = Complex();
        }
        // Divide the pivot row to make its leading entry one.
        for (int j = 0; j < n; j++) {
            a.cell[k][j] = a.cell[k][j].div(pivot);
            right.cell[k][j] = right.cell[k][j].div(pivot);
        }
    }
    return right;
}

Matrix divide(const Matrix& a, const Matrix& b) {
    if (a.cols != b.rows) error();
    Matrix inv = inverse(b);
    Matrix result = multiply(a, inv);
    // Ignore small cancellation errors in A times the inverse of B.
    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            float realSum = 0, imgSum = 0;
            for (int k = 0; k < a.cols; k++) {
                Complex term = a.cell[i][k].mul(inv.cell[k][j]);
                realSum += fabs(term.get_real());
                imgSum += fabs(term.get_img());
            }
            float r = result.cell[i][j].get_real();
            float im = result.cell[i][j].get_img();
            if (fabs(r) < realSum * 0.000001f) r = 0;
            if (fabs(im) < imgSum * 0.000001f) im = 0;
            result.cell[i][j] = Complex(r, im);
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
    Matrix a(2, 2), expected(2, 2), id(2, 2);
    a.cell[0][1] = Complex(0, 1);
    a.cell[1][0] = Complex(2);
    expected.cell[0][1] = Complex(0.5f);
    expected.cell[1][0] = Complex(0, -1);
    id.cell[0][0] = id.cell[1][1] = Complex(1);
    check("Complex inverse", equalMatrix(inverse(a), expected));
    check("A / A", equalMatrix(divide(a, a), id));
    Matrix b(1, 2), answer(1, 2);
    b.cell[0][0] = Complex(4);
    b.cell[0][1] = Complex(0, 3);
    answer.cell[0][0] = Complex(3);
    answer.cell[0][1] = Complex(2);
    check("Rectangular division", equalMatrix(divide(b, a), answer));

    check("Inverse of identity", equalMatrix(inverse(id), id));
    return failures;
}
