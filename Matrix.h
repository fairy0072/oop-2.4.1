#pragma once
#pragma once
#include <iostream>
#include <string>

using namespace std;

class Matrix {
private:
    // Максимально можливий розмір масиву заданий константою
    static const int MAX_SIZE = 10;

    int size; // Поточний розмір N для матриці N x N
    int data[MAX_SIZE][MAX_SIZE]; // Статичний двовимірний масив

public:
    // Конструктори
    Matrix();                           // Без аргументів
    Matrix(int n);                      // Ініціалізації (з розміром)
    Matrix(const Matrix& other);        // Копіювання

    // Методи доступу (геттери та сеттери)
    int getSize() const;
    void setSize(int n);                // З жорстким контролем аргументу
    int getElement(int i, int j) const;
    void setElement(int i, int j, int value);

    // Варіант 7: обчислення норми матриці
    double norm() const;

    // Перевантаження операцій як методів класу
    Matrix& operator=(const Matrix& other); // Присвоєння
    int* operator[](int index);             // Індексування []
    operator string() const;                // Приведення до рядка

    // Інкремент та декремент (префіксні та постфіксні форми)
    Matrix& operator++();    // Префіксний інкремент
    Matrix operator++(int);  // Постфіксний інкремент
    Matrix& operator--();    // Префіксний декремент
    Matrix operator--(int);  // Постфіксний декремент

    // Перевантаження операцій як зовнішніх дружніх функцій
    // Варіант 7: множення матриці на скаляр
    friend Matrix operator*(const Matrix& m, int scalar);
    friend Matrix operator*(int scalar, const Matrix& m);

    // Варіант 7: порівняння матриць
    friend bool operator==(const Matrix& a, const Matrix& b);
    friend bool operator!=(const Matrix& a, const Matrix& b);

    // Введення та виведення
    friend ostream& operator<<(ostream& out, const Matrix& m);
    friend istream& operator>>(istream& in, Matrix& m);
};