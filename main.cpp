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

int main() {
    static Matrix a, b, result;
    a = readMatrix(readLine());
    string op = readLine();
    if (op == "+" || op == "-" || op == "*" || op == "/")
        b = readMatrix(readLine());

    if (op == "+") result = add(a, b);
    else if (op == "-") result = subtract(a, b);
    else if (op == "*") result = multiply(a, b);
    else if (op == "/") result = divide(a, b);
    else if (op == "^") result = power(a, readPower(readLine()));
    else if (op == "T") result = transpose(a);
    else if (op == "I") result = inverse(a);
    else if (op == "D") {
        cout << numberText(determinant(a));
        return 0;
    }
    else error();

    cout << matrixText(result);
    return 0;
}
