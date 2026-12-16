#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Режимы выбора вывода.
 */
enum menu_choice {
    CHOICE_DAY = 1,
    CHOICE_MONTH = 2
};

/**
 * @brief Перечисление дней недели.
 */
enum days {
    MONDAY = 1,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY
};

/**
 * @brief Перечисление месяцев года.
 */
enum months {
    JANUARY = 1,
    FEBRUARY,
    MARCH,
    APRIL,
    MAY,
    JUNE,
    JULY,
    AUGUST,
    SEPTEMBER,
    OCTOBER,
    NOVEMBER,
    DECEMBER
};

/**
 * @brief Ввод целого числа с проверкой корректности.
 * @return Введённое целое число.
 */
int input(void);

/**
 * @brief Вывод названия дня недели по номеру.
 * @param day Номер дня недели (1-7).
 */
void print_day(const int day);

/**
 * @brief Вывод названия месяца по номеру.
 * @param month Номер месяца (1-12).
 */
void print_month(const int month);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    printf("Choose mode (1 - day of week, 2 - month): ");
    const int mode = input();

    switch (mode) {
    case CHOICE_DAY:
        printf("Enter day number (1-7): ");
        print_day(input());
        break;
    case CHOICE_MONTH:
        printf("Enter month number (1-12): ");
        print_month(input());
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

void print_day(const int day)
{
    switch (day) {
    case MONDAY:
        printf("Monday\n");
        break;
    case TUESDAY:
        printf("Tuesday\n");
        break;
    case WEDNESDAY:
        printf("Wednesday\n");
        break;
    case THURSDAY:
        printf("Thursday\n");
        break;
    case FRIDAY:
        printf("Friday\n");
        break;
    case SATURDAY:
        printf("Saturday\n");
        break;
    case SUNDAY:
        printf("Sunday\n");
        break;
    default:
        printf("Invalid day number\n");
        exit(EXIT_FAILURE);
    }
}

void print_month(const int month)
{
    switch (month) {
    case JANUARY:
        printf("January\n");
        break;
    case FEBRUARY:
        printf("February\n");
        break;
    case MARCH:
        printf("March\n");
        break;
    case APRIL:
        printf("April\n");
        break;
    case MAY:
        printf("May\n");
        break;
    case JUNE:
        printf("June\n");
        break;
    case JULY:
        printf("July\n");
        break;
    case AUGUST:
        printf("August\n");
        break;
    case SEPTEMBER:
        printf("September\n");
        break;
    case OCTOBER:
        printf("October\n");
        break;
    case NOVEMBER:
        printf("November\n");
        break;
    case DECEMBER:
        printf("December\n");
        break;
    default:
        printf("Invalid month number\n");
        exit(EXIT_FAILURE);
    }
}