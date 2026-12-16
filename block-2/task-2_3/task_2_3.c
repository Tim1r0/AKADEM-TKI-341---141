#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Перечисление геометрических фигур.
 */
enum figures {
    TRIANGLE = 1,
    SQUARE,
    RECTANGLE,
    RHOMBUS,
    PARALLELOGRAM,
    TRAPEZE
};

/**
 * @brief Ввод целого числа с проверкой корректности.
 * @return Введённое целое число.
 */
int input(void);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    printf("Select figure (1 - triangle, 2 - square, 3 - rectangle, "
           "4 - rhombus, 5 - parallelogram, 6 - trapeze): ");
    const int figure = input();

    switch (figure) {
    case TRIANGLE:
        printf("Triangle area: S = 0.5 * a * h\n");
        break;
    case SQUARE:
        printf("Square area: S = a * a\n");
        break;
    case RECTANGLE:
        printf("Rectangle area: S = a * b\n");
        break;
    case RHOMBUS:
        printf("Rhombus area: S = 0.5 * d1 * d2\n");
        break;
    case PARALLELOGRAM:
        printf("Parallelogram area: S = a * h\n");
        break;
    case TRAPEZE:
        printf("Trapeze area: S = 0.5 * (a + b) * h\n");
        break;
    default:
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    return 0;
}

int input(void)
{
    int number = 0;
    if (scanf("%d", &number) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return number;
}