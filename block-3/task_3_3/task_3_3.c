#include <math.h>
#include <stdio.h>

/**
 * @brief Вычисление точного значения функции (e^x + e^-x) / 2.
 * @param x Значение аргумента.
 * @return Значение функции в точке x.
 */
double exact_func(const double x);

/**
 * @brief Вычисление суммы функционального ряда с заданной точностью.
 * @param x Значение аргумента.
 * @param eps Требуемая точность.
 * @return Приближённое значение суммы ряда.
 */
double series_sum(const double x, const double eps);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    const double a = 0.1;
    const double b = 1.0;
    const double h = 0.1;
    const double eps = 1e-4;

    printf("x\t|\ty(x)\t\t|\tS(x)\n");
    printf("--------+-----------------------+------------------\n");

    for (double x = a; x <= b + 1e-9; x += h) {
        printf("%.2f\t|\t%f\t|\t%f\n", x, exact_func(x), series_sum(x, eps));
    }

    return 0;
}

double exact_func(const double x)
{
    return (exp(x) + exp(-x)) / 2.0;
}

double series_sum(const double x, const double eps)
{
    double term = 1.0;
    double sum = 0.0;
    int k = 0;

    while (fabs(term) >= eps) {
        sum += term;
        k++;
        term *= (x * x) / ((2.0 * k - 1.0) * (2.0 * k));
    }

    return sum;
}