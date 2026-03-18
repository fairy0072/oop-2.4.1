#include <iostream>
#include <windows.h> // Підключено для Windows-кодування
#include "Matrix.h"

using namespace std;

// Структура-копія класу для демонстрації #pragma pack(1)
#pragma pack(push, 1)
class MatrixPacked {
    int size;
    int data[10][10];
};
#pragma pack(pop)

int main() {
    // Встановлення кодування 1251 (Windows-1251) для консолі
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Демонстрація конструкторів ===" << endl;
    Matrix m1;                  // Конструктор за замовчуванням
    Matrix m2(3);               // Конструктор ініціалізації

    cout << "Введіть матрицю m1:" << endl;
    cin >> m1;

    Matrix m3 = m1;             // Конструктор копіювання

    cout << "\nМатриця m1:\n" << m1;
    cout << "Матриця m3 (копія m1):\n" << m3;

    cout << "\n=== Робота з елементами (перевантаження []) ===" << endl;
    m3[0][0] = 99; // Змінюємо один елемент
    cout << "Змінена матриця m3:\n" << m3;

    cout << "=== Варіант 7: Норма матриці ===" << endl;
    cout << "Норма m1: " << m1.norm() << endl;

    cout << "\n=== Варіант 7: Множення на скаляр ===" << endl;
    Matrix m4 = m1 * 2;
    Matrix m5 = 3 * m1;
    cout << "m1 * 2:\n" << m4;
    cout << "3 * m1:\n" << m5;

    cout << "=== Варіант 7: Порівняння матриць ===" << endl;
    if (m1 == m3) cout << "m1 дорівнює m3" << endl;
    else cout << "m1 НЕ дорівнює m3" << endl;

    cout << "\n=== Демонстрація інкременту та декременту ===" << endl;
    cout << "Початкова m2:\n" << m2;
    m2++; // Постфіксний
    cout << "m2 після m2++:\n" << m2;
    ++m2; // Префіксний
    cout << "m2 після ++m2:\n" << m2;
    --m2; // Декремент
    cout << "m2 після --m2:\n" << m2;

    cout << "=== Масив об'єктів ===" << endl;
    Matrix arr[2] = { Matrix(2), Matrix(2) };
    arr[0][0][0] = 5;
    cout << "arr[0]:\n" << arr[0];

    cout << "=== Розміри класів ===" << endl;
    cout << "Розмір класу Matrix: " << sizeof(Matrix) << " байт" << endl;
    cout << "Розмір класу (з #pragma pack(1)): " << sizeof(MatrixPacked) << " байт" << endl;

    // Затримка екрану, щоб консоль не закривалась відразу (за бажанням)
    system("pause");

    return 0;
}