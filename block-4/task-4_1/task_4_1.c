#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_VAL (-20)
#define MAX_VAL 40

/**
 * @brief Варианты заполнения массива.
 */
enum fill_mode {
    FILL_MANUAL = 1,
    FILL_RANDOM = 2
};

/**
 * @brief Ввод целого числа с проверкой корректности.
 * @param prompt Приглашение ко вводу.
 * @return Введённое целое число.
 */
int input_int(const char* prompt);

/**
 * @brief Выделение памяти под целочисленный массив.
 * @param size Размер массива.
 * @return Указатель на выделенный массив.
 */
int* create_array(const size_t size);

/**
 * @brief Создание копии массива.
 * @param src Исходный массив.
 * @param size Размер массива.
 * @return Указатель на копию массива.
 */
int* copy_array(const int* src, const size_t size);

/**
 * @brief Ручное заполнение массива с проверкой интервала.
 * @param arr Массив.
 * @param size Размер массива.
 */
void fill_manual(int* arr, const size_t size);

/**
 * @brief Заполнение массива случайными числами из интервала [-20; 40].
 * @param arr Массив.
 * @param size Размер массива.
 */
void fill_random(int* arr, const size_t size);

/**
 * @brief Печать массива на экран.
 * @param arr Массив.
 * @param size Размер массива.
 */
void print_array(const int* arr, const size_t size);

/**
 * @brief Замена минимального элемента массива на средний элемент.
 * @param arr Массив.
 * @param size Нечётный размер массива.
 */
void replace_min_with_middle(int* arr, const size_t size);

/**
 * @brief Вывод индексов элементов, больших предыдущего элемента.
 * @param arr Массив.
 * @param size Размер массива.
 */
void print_greater_than_prev(const int* arr, const size_t size);

/**
 * @brief Проверка наличия не менее двух пар соседних элементов одного знака.
 * @param arr Массив.
 * @param size Размер массива.
 * @return 1 если пары есть, иначе 0.
 */
int has_two_same_sign_pairs(const int* arr, const size_t size);

/**
 * @brief Точка входа в программу.
 * @return Возвращает 0 в случае успеха.
 */
int main(void)
{
    const int mode = input_int("Fill mode (1 - manual, 2 - random): ");
    if (mode != FILL_MANUAL && mode != FILL_RANDOM) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }

    const int n = input_int("Enter odd array size n (n > 0): ");
    if (n <= 0 || n % 2 == 0) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }
    const size_t size = (size_t)n;

    int* arr = create_array(size);
    if (mode == FILL_MANUAL) {
        fill_manual(arr, size);
    } else {
        fill_random(arr, size);
    }

    printf("Source array: ");
    print_array(arr, size);

    int* task1_arr = copy_array(arr, size);
    replace_min_with_middle(task1_arr, size);
    printf("Task 1 (replace min with middle): ");
    print_array(task1_arr, size);

    printf("Task 2 (indices where a[i] > a[i-1]): ");
    print_greater_than_prev(arr, size);

    printf("Task 3 (two pairs with same sign): %s\n",
           has_two_same_sign_pairs(arr, size) ? "Yes" : "No");

    free(task1_arr);
    free(arr);
    return 0;
}

int input_int(const char* prompt)
{
    if (prompt != NULL) {
        printf("%s", prompt);
    }
    int value = 0;
    if (scanf("%d", &value) != 1) {
        printf("Input error\n");
        exit(EXIT_FAILURE);
    }
    return value;
}

int* create_array(const size_t size)
{
    int* arr = (int*)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    return arr;
}

int* copy_array(const int* src, const size_t size)
{
    int* dst = create_array(size);
    for (size_t i = 0; i < size; i++) {
        dst[i] = src[i];
    }
    return dst;
}

void fill_manual(int* arr, const size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf("arr[%zu] (from %d to %d): ", i, MIN_VAL, MAX_VAL);
        const int val = input_int(NULL);
        if (val < MIN_VAL || val > MAX_VAL) {
            printf("Input error\n");
            exit(EXIT_FAILURE);
        }
        arr[i] = val;
    }
}

void fill_random(int* arr, const size_t size)
{
    srand((unsigned int)time(NULL));
    for (size_t i = 0; i < size; i++) {
        arr[i] = MIN_VAL + rand() % (MAX_VAL - MIN_VAL + 1);
    }
}

void print_array(const int* arr, const size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i + 1 < size) ? " " : "");
    }
    printf("\n");
}

void replace_min_with_middle(int* arr, const size_t size)
{
    size_t min_idx = 0;
    for (size_t i = 1; i < size; i++) {
        if (arr[i] < arr[min_idx]) {
            min_idx = i;
        }
    }
    arr[min_idx] = arr[size / 2];
}

void print_greater_than_prev(const int* arr, const size_t size)
{
    int found = 0;
    for (size_t i = 1; i < size; i++) {
        if (arr[i] > arr[i - 1]) {
            printf("%zu ", i);
            found = 1;
        }
    }
    if (!found) {
        printf("None");
    }
    printf("\n");
}

int has_two_same_sign_pairs(const int* arr, const size_t size)
{
    int pairs = 0;
    for (size_t i = 1; i < size; i++) {
        if ((arr[i] > 0 && arr[i - 1] > 0) || (arr[i] < 0 && arr[i - 1] < 0)) {
            pairs++;
        }
    }
    return pairs >= 2;
}