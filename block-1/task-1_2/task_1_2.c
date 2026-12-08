#define _USE_MATH_DEFINES

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Ввод вещественного числа с проверкой корректности.
 * @return Введённое число.
 */
double input(void);

/**
 * @brief Вычисление объёма конуса, вписанного в шар.
 * @param alpha Угол при вершине в осевом сечении конуса (в радианах).
 * @param radius Радиус шара.
 * @return Объём конуса.
 */
double cone_volume(const double alpha, const double radius);

/**
 * @brief Вычисление площади полной поверхности конуса, вписанного в шар.
 * @param alpha Угол при вершине в осевом сечении конуса (в радианах).
 * @param radius Радиус шара.
 * @return Площадь полной поверхности конуса.
 */
double cone_total_area(const double alpha, const double radius);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    printf("Enter alpha in radians (0 < alpha < pi): ");
    const double alpha = input();

    printf("Enter R (R > 0): ");
    const double radius = input();

    if (radius <= 0.0 || alpha <= 0.0 || alpha >= M_PI) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    printf("Volume of cone: %f\n", cone_volume(alpha, radius));
    printf("Total surface area of cone: %f\n", cone_total_area(alpha, radius));

    return 0;
}

double input(void)
{
    double value = 0.0;
    if (scanf("%lf", &value) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return value;
}

double cone_volume(const double alpha, const double radius)
{
    const double r = radius * sin(alpha);
    const double half_cos = cos(alpha / 2.0);
    const double h = 2.0 * radius * half_cos * half_cos;
    return (1.0 / 3.0) * M_PI * r * r * h;
}

double cone_total_area(const double alpha, const double radius)
{
    const double r = radius * sin(alpha);
    const double l = 2.0 * radius * cos(alpha / 2.0);
    return M_PI * r * (l + r);
}