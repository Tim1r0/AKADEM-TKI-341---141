#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Вычисление пройденного расстояния.
 * @param force Сила тяги в кН.
 * @param work Совершённая работа в МДж.
 * @return Пройденный путь в метрах.
 */
double calc_distance(const double force, const double work);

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
    printf("Enter force F (kN): ");
    const double force = input();

    printf("Enter work A (MJ): ");
    const double work = input();

    if (force <= 0.0 || work < 0.0) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    printf("Distance S = %f m\n", calc_distance(force, work));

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

double calc_distance(const double force, const double work)
{
    const double si_factor = 1000.0;
    return (work * si_factor) / force;
}