#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Вычисление суммы членов последовательности от k = 0 до n.
 * @param n Верхняя граница индекса k.
 * @return Сумма последовательности.
 */
double sum_first_n(const int n);

/**
 * @brief Вычисление суммы членов последовательности, по модулю не меньших e.
 * @param eps Пороговое значение e.
 * @return Сумма последовательности.
 */
double sum_by_eps(const double eps);

/**
 * @brief Вычисление рекуррентного множителя перехода от члена k к k+1.
 * @param k Текущий индекс члена последовательности.
 * @return Множитель для следующего члена.
 */
double recurrent(const int k);

/**
 * @brief Ввод целого числа с проверкой корректности.
 * @return Введённое целое число.
 */
int input_int(void);

/**
 * @brief Ввод вещественного числа с проверкой корректности.
 * @return Введённое вещественное число.
 */
double input_double(void);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    printf("Enter n (n >= 0): ");
    const int n = input_int();
    if (n < 0) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    printf("Enter e (e > 0): ");
    const double eps = input_double();
    if (eps <= DBL_EPSILON) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    printf("Sum (n = %d): %f\n", n, sum_first_n(n));
    printf("Sum (|a_k| >= %g): %f\n", eps, sum_by_eps(eps));

    return 0;
}

int input_int(void)
{
    int number = 0;
    if (scanf("%d", &number) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return number;
}

double input_double(void)
{
    double number = 0.0;
    if (scanf("%lf", &number) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return number;
}

double recurrent(const int k)
{
    return -1.0 / ((2.0 * k + 1.0) * (2.0 * k + 2.0));
}

double sum_first_n(const int n)
{
    double current = 1.0;
    double sum = current;

    for (int k = 0; k < n; k++) {
        current *= recurrent(k);
        sum += current;
    }
    return sum;
}

double sum_by_eps(const double eps)
{
    double current = 1.0;
    double sum = 0.0;

    for (int k = 0; fabs(current) >= eps - DBL_EPSILON; k++) {
        sum += current;
        current *= recurrent(k);
    }
    return sum;
}