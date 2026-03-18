#include "Matrix.h"
#include <sstream>
#include <cmath>
#include <stdexcept>

using namespace std;

// --- Конструктори ---

Matrix::Matrix() {
    size = 1; // Розмір за замовчуванням 1x1
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            data[i][j] = 0;
}

Matrix::Matrix(int n) {
    setSize(n);
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            data[i][j] = 0;
}

Matrix::Matrix(const Matrix& other) {
    size = other.size;
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            data[i][j] = other.data[i][j];
}

// --- Методи доступу ---

int Matrix::getSize() const {
    return size;
}

void Matrix::setSize(int n) {
    // Контроль коректності: перевірку обійти неможливо завдяки exception
    if (n < 1 || n > MAX_SIZE) {
        throw invalid_argument("Розмір матриці має бути від 1 до " + to_string(MAX_SIZE));
    }
    size = n;
}

int Matrix::getElement(int i, int j) const {
    if (i < 0 || i >= size || j < 0 || j >= size)
        throw out_of_range("Індекс поза межами матриці");
    return data[i][j];
}

void Matrix::setElement(int i, int j, int value) {
    if (i < 0 || i >= size || j < 0 || j >= size)
        throw out_of_range("Індекс поза межами матриці");
    data[i][j] = value;
}

// --- Варіант 7: Норма матриці ---

double Matrix::norm() const {
    double sumOfSquares = 0;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            sumOfSquares += data[i][j] * data[i][j];
        }
    }
    return sqrt(sumOfSquares);
}

// --- Перевантаження операторів (Методи) ---

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        size = other.size;
        for (int i = 0; i < MAX_SIZE; ++i)
            for (int j = 0; j < MAX_SIZE; ++j)
                data[i][j] = other.data[i][j];
    }
    return *this;
}

int* Matrix::operator[](int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Індекс рядка поза межами");
    }
    // Повертаємо вказівник на рядок, щоб можна було робити matrix[i][j]
    return data[index];
}

Matrix::operator string() const {
    stringstream ss;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            ss << data[i][j] << "\t";
        }
        ss << "\n";
    }
    return ss.str();
}

// --- Інкремент та Декремент ---

Matrix& Matrix::operator++() { // Префіксний
    for (int i = 0; i < size; ++i)
        for (int j = 0; j < size; ++j)
            ++data[i][j];
    return *this;
}

Matrix Matrix::operator++(int) { // Постфіксний
    Matrix temp(*this);
    ++(*this);
    return temp;
}

Matrix& Matrix::operator--() { // Префіксний
    for (int i = 0; i < size; ++i)
        for (int j = 0; j < size; ++j)
            --data[i][j];
    return *this;
}

Matrix Matrix::operator--(int) { // Постфіксний
    Matrix temp(*this);
    --(*this);
    return temp;
}

// --- Перевантаження операторів (Дружні функції) ---

Matrix operator*(const Matrix& m, int scalar) {
    Matrix result(m);
    for (int i = 0; i < result.size; ++i)
        for (int j = 0; j < result.size; ++j)
            result.data[i][j] *= scalar;
    return result;
}

Matrix operator*(int scalar, const Matrix& m) {
    return m * scalar;
}

bool operator==(const Matrix& a, const Matrix& b) {
    if (a.size != b.size) return false;
    for (int i = 0; i < a.size; ++i)
        for (int j = 0; j < a.size; ++j)
            if (a.data[i][j] != b.data[i][j])
                return false;
    return true;
}

bool operator!=(const Matrix& a, const Matrix& b) {
    return !(a == b);
}

ostream& operator<<(ostream& out, const Matrix& m) {
    out << string(m);
    return out;
}

istream& operator>>(istream& in, Matrix& m) {
    cout << "Введіть розмір матриці N (від 1 до 10): ";
    int n;
    in >> n;
    m.setSize(n);

    cout << "Введіть елементи матриці (" << n << "x" << n << "): \n";
    for (int i = 0; i < m.size; ++i) {
        for (int j = 0; j < m.size; ++j) {
            in >> m.data[i][j];
        }
    }
    return in;
}