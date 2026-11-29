// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include <limits>
#include <clocale>
#include "tmatrix.h"
//---------------------------------------------------------------------------

typedef TDynamicMatrix<double> Matrix;
typedef TDynamicVector<double> Vector;

// Сбрасывает ошибочное состояние потока и выбрасывает остаток строки
void resetInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Читает число типа T; при неверном вводе просит повторить
template<typename T>
T readValue(const char* prompt)
{
    T x;
    cout << prompt;
    while (!(cin >> x))
    {
        if (cin.eof())
            throw runtime_error("Ввод завершён");
        resetInput();
        cout << "Неверный ввод, повторите: ";
    }
    return x;
}

size_t readSize()
{
    while (true)
    {
        long long n = readValue<long long>("Размер матриц (1.." "10000): ");
        if (n >= 1 && n <= MAX_MATRIX_SIZE)
            return (size_t)n;
        cout << "Размер должен быть от 1 до " << MAX_MATRIX_SIZE << endl;
    }
}

void readMatrix(Matrix& m, const char* name)
{
    cout << "Введите матрицу " << name << " (" << m.size() << "x" << m.size()
        << ", по строкам, элементы через пробел):" << endl;
    while (!(cin >> m))
    {
        if (cin.eof())
            throw runtime_error("Ввод завершён");
        resetInput();
        cout << "Неверный ввод, введите матрицу заново:" << endl;
    }
}

void readVector(Vector& v)
{
    cout << "Введите вектор из " << v.size() << " элементов:" << endl;
    while (!(cin >> v))
    {
        if (cin.eof())
            throw runtime_error("Ввод завершён");
        resetInput();
        cout << "Неверный ввод, введите вектор заново:" << endl;
    }
}

void printMenu()
{
    cout << endl
        << "1  - ввести матрицу A" << endl
        << "2  - ввести матрицу B" << endl
        << "3  - показать A и B" << endl
        << "4  - A + B" << endl
        << "5  - A - B" << endl
        << "6  - A * B" << endl
        << "7  - A == B ?" << endl
        << "8  - A * число" << endl
        << "9  - A * вектор" << endl
        << "10 - C = A (копирование), показать C" << endl
        << "11 - изменить размер (матрицы обнулятся)" << endl
        << "0  - выход" << endl;
}
//---------------------------------------------------------------------------

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Тестирование класса работы с матрицами" << endl;

    try
    {
        size_t n = readSize();
        Matrix a(n), b(n);

        while (true)
        {
            printMenu();
            int cmd = readValue<int>("Выбор: ");
            try
            {
                switch (cmd)
                {
                case 0:
                    return 0;
                case 1:
                    readMatrix(a, "A");
                    break;
                case 2:
                    readMatrix(b, "B");
                    break;
                case 3:
                    cout << "A =" << endl << a << "B =" << endl << b;
                    break;
                case 4:
                    cout << "A + B =" << endl << a + b;
                    break;
                case 5:
                    cout << "A - B =" << endl << a - b;
                    break;
                case 6:
                    cout << "A * B =" << endl << a * b;
                    break;
                case 7:
                    cout << (a == b ? "Матрицы равны" : "Матрицы не равны") << endl;
                    break;
                case 8:
                {
                    double k = readValue<double>("Число: ");
                    cout << "A * " << k << " =" << endl << a * k;
                    break;
                }
                case 9:
                {
                    Vector v(n);
                    readVector(v);
                    cout << "A * v = " << a * v << endl;
                    break;
                }
                case 10:
                {
                    Matrix c(1);
                    c = a; // присваивание матриц (размер c подстраивается под a)
                    cout << "C =" << endl << c;
                    break;
                }
                case 11:
                    n = readSize();
                    a = Matrix(n);
                    b = Matrix(n);
                    break;
                default:
                    cout << "Неизвестная команда" << endl;
                }
            }
            catch (const runtime_error&)
            {
                throw; // конец ввода — выходим
            }
            catch (const exception& e)
            {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }
    catch (const exception& e)
    {
        cout << endl << e.what() << endl;
    }
    return 0;
}
//---------------------------------------------------------------------------