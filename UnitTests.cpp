#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#include <cmath>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

double f(double a, double b, double x)
{
    return a * x * x * sin(x) + b;
}

void checkValidParams(double x1, double x2, double eps)
{
    if (x1 >= x2)
        throw std::out_of_range("Помилка: x1 має бути менше x2");
    if (eps <= 0)
        throw std::out_of_range("Помилка: epsilon має бути більше 0");
}

double bisection(double a, double b, double x1, double x2, double eps, int& iterations)
{
    if (f(a, b, x1) * f(a, b, x2) > 0)
        throw std::runtime_error("На проміжку [x1, x2] немає кореня");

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

TEST_CLASS(BisectionTests)
{
public:

    TEST_METHOD(checkValidParams_CorrectValues_NoException)
    {
        checkValidParams(0.0, 2.0, 0.001);
    }

    TEST_METHOD(checkValidParams_X1GreaterThanX2_ThrowsException)
    {
        Assert::ExpectException<std::out_of_range>([]() {
            checkValidParams(5.0, 2.0, 0.001);
            });
    }

    TEST_METHOD(checkValidParams_EpsNegative_ThrowsException)
    {
        Assert::ExpectException<std::out_of_range>([]() {
            checkValidParams(0.0, 2.0, -0.1);
            });
    }

    TEST_METHOD(f_SimpleValues_ReturnsCorrect)
    {
        double result = f(1.0, 0.0, 0.0);
        Assert::AreEqual(0.0, result, 0.0001);
    }
};