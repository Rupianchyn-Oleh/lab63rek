#include <iostream>
#include <iomanip>
#include <locale>
#include <string>

// *** ДОДАННЯ ДЛЯ КОРЕКТНОГО ВИВЕДЕННЯ КИРИЛИЦІ В КОНСОЛІ WINDOWS ***
#ifdef _WIN32
#include <windows.h>
void setConsoleEncoding() {
    // Встановлюємо кодування консолі на UTF-8 (для сучасних терміналів Windows)
    SetConsoleOutputCP(CP_UTF8);
    // Встановлюємо локаль C++
    std::setlocale(LC_ALL, "uk_UA.UTF-8");
}
#else
void setConsoleEncoding() {
    // Для Linux/macOS
    std::setlocale(LC_ALL, "uk_UA.UTF-8");
}
#endif

int* createArray(int size) {
    if (size <= 0) return nullptr;
    int* arr = new int[size];
    for (int i = 0; i < size; ++i) {
        arr[i] = (i + 1) * 10; // 10, 20, 30...
    }
    return arr;
}

// ОСНОВНЕ ЗАВДАННЯ: Допоміжна рекурсивна функція для обчислення суми
long long calculateArraySumRecursiveHelper(const int* arr, int size) {
    // Базовий випадок: якщо масив порожній
    if (size <= 0) {
        return 0;
    }
    // Рекурсивний крок
    return arr[size - 1] + calculateArraySumRecursiveHelper(arr, size - 1);
}

// Функція-обгортка для обчислення суми елементів масиву (РЕКУРСИВНИЙ)
long long calculateArraySumRecursive(const int* arr, int size) {
    if (arr == nullptr) {
        return 0;
    }
    return calculateArraySumRecursiveHelper(arr, size);
}

// Функція для виведення масиву
void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) {
        std::cout << "[ПУСТО]";
        return;
    }
    std::cout << "[";
    for (int i = 0; i < size; ++i) {
        std::cout << std::setw(4) << arr[i];
        if (i < size - 1) {
            std::cout << " | ";
        }
    }
    std::cout << "]";
}

// --- Шаблони Функцій (Рекурсивний Спосіб) ---

// Шаблон допоміжної рекурсивної функції для обчислення суми
template <typename T>
T calculateArraySumRecursiveTemplateHelper(const T* arr, int size) {
    if (size <= 0) {
        return T(); // Повертає 0 або 0.0
    }
    return arr[size - 1] + calculateArraySumRecursiveTemplateHelper(arr, size - 1);
}

// Шаблон функції-обгортки для обчислення суми (Універсальний алгоритм)
template <typename T>
T calculateArraySumRecursiveTemplate(const T* arr, int size) {
    if (arr == nullptr) {
        return T();
    }
    return calculateArraySumRecursiveTemplateHelper(arr, size);
}

// Шаблон функції для виведення масиву
template <typename T>
void printArrayTemplate(const T* arr, int size) {
    if (arr == nullptr || size <= 0) {
        std::cout << "[ПУСТО]";
        return;
    }
    std::cout << "[";
    for (int i = 0; i < size; ++i) {
        std::cout << std::fixed << std::setprecision(2) << std::setw(6) << arr[i];
        if (i < size - 1) {
            std::cout << " | ";
        }
    }
    std::cout << "]";
}

// --- Головна Функція для Демонстрації Рекурсивного Способу ---
int main() {
    // *** ВИКЛИК ФУНКЦІЇ ДЛЯ ВИПРАВЛЕННЯ КОДУВАННЯ ***
    setConsoleEncoding();
    // *************************************************

    std::cout << "========================================================\n";
    std::cout << "           2. РЕКУРСИВНИЙ СПОСІБ\n";
    std::cout << "========================================================\n\n";

    // --- Демонстрація Звичайних Функцій (int) ---
    std::cout << "--- 2.1. Звичайні Функції ---\n";
    const int sizeInt = 6;
    int* intArray = createArray(sizeInt); // Сформувати масив: 10, 20, 30, 40, 50, 60

    std::cout << "Масив int: "; // Виправлено
    printArray(intArray, sizeInt); // Вивести масив
    std::cout << "\n";

    long long sumInt = calculateArraySumRecursive(intArray, sizeInt); // Обчислити суму
    std::cout << "Сума елементів (рекурсивно): " << sumInt << "\n\n"; // Виправлено

    delete[] intArray;

    // --- Демонстрація Шаблонів Функцій (float) ---
    std::cout << "--- 2.2. Шаблони Функцій ---\n";
    const int sizeFloat = 3;
    float floatArray[] = { 5.5f, 10.25f, 15.0f }; // Сформувати масив

    std::cout << "Масив float: "; // Виправлено
    printArrayTemplate(floatArray, sizeFloat); // Вивести масив
    std::cout << "\n";

    float sumFloat = calculateArraySumRecursiveTemplate(floatArray, sizeFloat); // Обчислити суму
    std::cout << "Сума елементів (рекурсивно): " << std::fixed << std::setprecision(2) << sumFloat << "\n"; // Виправлено

    return 0;
}