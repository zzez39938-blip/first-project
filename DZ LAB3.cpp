#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <windows.h>
using namespace std;

double f(double a, double b, double x)
{
    return a * x * x * sin(x) + b;
}

void checkValidInput()
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        throw invalid_argument("Помилка: введено не число");
    }
}

void checkValidParams(double x1, double x2, double eps)
{
    if (x1 >= x2)
    {
        throw out_of_range("Помилка: x1 має бути менше x2");
    }
    if (eps <= 0)
    {
        throw out_of_range("Помилка: epsilon має бути більше 0");
    }
}

double bisection(double a, double b, double x1, double x2, double eps, int& iterations)
{
    if (f(a, b, x1) * f(a, b, x2) > 0)
    {
        throw runtime_error("На проміжку [x1, x2] немає кореня (або їх парна кількість)");
    }

    double xmid;
    iterations = 0;

    while ((x2 - x1) > eps)
    {
        xmid = (x1 + x2) / 2.0;
        iterations++;

        if (f(a, b, x1) * f(a, b, xmid) <= 0)
            x2 = xmid;
        else
            x1 = xmid;
    }

    return (x1 + x2) / 2.0;
}

int main()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try
    {
        double a, b, x1, x2, eps;
        int iterations = 0;

        cout << "Enter a: ";
        cin >> a;
        checkValidInput();

        cout << "Enter b: ";
        cin >> b;
        checkValidInput();

        cout << "Enter x1: ";
        cin >> x1;
        checkValidInput();

        cout << "Enter x2: ";
        cin >> x2;
        checkValidInput();

        cout << "Enter epsilon: ";
        cin >> eps;
        checkValidInput();

        checkValidParams(x1, x2, eps);

        double root = bisection(a, b, x1, x2, eps, iterations);

        cout << "\nRoot x = " << root << endl;
        cout << "f(x) = " << f(a, b, root) << endl;
        cout << "Iterations: " << iterations << endl;
    }
    catch (const exception& e)
    {
        cerr << "\n" << e.what() << endl;
    }

}