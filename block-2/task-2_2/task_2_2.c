#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Вычисление значения функции y по заданному x и константе a.
 * @param a Константа a.
 * @param x Введённое значение x.
 * @return Значение функции y.
 */
double func_y(const double a, const double x);

/**
 * @brief Ввод вещественного числа с проверкой корректности.
 * @return Введённое число.
 */
double input(void);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    const double a = 20.3;

    printf("Enter x: ");
    const double x = input();

    printf("y = %f\n", func_y(a, x));

    return 0;
}

double input(void)
{
    double number = 0.0;
    if (scanf("%lf", &number) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return number;
}

double func_y(const double a, const double x)
{
    if (x > 1.0) {
        return log10(x + 1.0);
    }
    return sin(2.0 * sqrt(fabs(a * x)));
}