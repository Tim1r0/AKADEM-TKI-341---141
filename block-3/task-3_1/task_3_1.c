#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Ввод вещественного числа с проверкой корректности.
 * @return Введённое число.
 */
double input(void);

/**
 * @brief Вычисление значения функции в точке x.
 * @param x Значение аргумента.
 * @return Значение функции y.
 */
double calc_y(const double x);

/**
 * @brief Табулирование функции на заданном интервале с шагом.
 * @param x_start Начало интервала.
 * @param x_end Конец интервала.
 * @param x_delta Шаг табулирования.
 */
void tabulate(const double x_start, const double x_end, const double x_delta);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    printf("Enter x_start: ");
    const double x_start = input();

    printf("Enter x_end: ");
    const double x_end = input();

    printf("Enter step dx: ");
    const double x_delta = input();

    if (x_delta <= 0.0 || x_start > x_end) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    printf("x\t\t|\ty\n");
    tabulate(x_start, x_end, x_delta);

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

double calc_y(const double x)
{
    const double t = tan(x);
    return t - pow(t, 3) / 3.0 + pow(t, 5) / 5.0 - 1.0 / 3.0;
}

void tabulate(const double x_start, const double x_end, const double x_delta)
{
    const double eps = 1e-9;
    for (double x = x_start; x <= x_end + eps; x += x_delta) {
        if (fabs(cos(x)) < 1e-12) {
            printf("%.4f\t\t|\tNo solution\n", x);
        } else {
            printf("%.4f\t\t|\t%f\n", x, calc_y(x));
        }
    }
}