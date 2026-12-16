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
 * @brief Ручное заполнение массива с проверкой интервала [-20; 40].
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
 * @brief Замена минимального по модулю положительного элемента последним элементом.
 * @param arr Массив.
 * @param size Размер массива.
 */
void replace_min_pos_with_last(int* arr, const size_t size);

/**
 * @brief Удаление элементов с нечётной последней цифрой, кратных 3.
 * @param arr Исходный массив.
 * @param size Исходный размер.
 * @param new_size Указатель для записи нового размера.
 * @return Новый отфильтрованный массив.
 */
int* remove_odd_last_div3(const int* arr, const size_t size, size_t* new_size);

/**
 * @brief Формирование массива A по правилу чётности элементов массива C.
 * @param arr Исходный массив C.
 * @param size Размер массива.
 * @return Сформированный массив A.
 */
int* build_array_a(const int* arr, const size_t size);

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

    const int n = input_int("Enter array size n (n > 0): ");
    if (n <= 0) {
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

    printf("Source array C: ");
    print_array(arr, size);

    int* task1_arr = copy_array(arr, size);
    replace_min_pos_with_last(task1_arr, size);
    printf("Task 1 (replace min positive with last): ");
    print_array(task1_arr, size);

    size_t filtered_size = 0;
    int* task2_arr = remove_odd_last_div3(arr, size, &filtered_size);
    printf("Task 2 (after deletion): ");
    print_array(task2_arr, filtered_size);

    int* task3_arr = build_array_a(arr, size);
    printf("Task 3 (array A): ");
    print_array(task3_arr, size);

    free(task1_arr);
    free(task2_arr);
    free(task3_arr);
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
        printf("C[%zu] (from %d to %d): ", i, MIN_VAL, MAX_VAL);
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
    if (size == 0 || arr == NULL) {
        printf("Empty\n");
        return;
    }
    for (size_t i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i + 1 < size) ? " " : "");
    }
    printf("\n");
}

void replace_min_pos_with_last(int* arr, const size_t size)
{
    int min_idx = -1;
    for (size_t i = 0; i < size; i++) {
        if (arr[i] > 0 && (min_idx == -1 || arr[i] < arr[min_idx])) {
            min_idx = (int)i;
        }
    }
    if (min_idx != -1) {
        arr[min_idx] = arr[size - 1];
    }
}

int* remove_odd_last_div3(const int* arr, const size_t size, size_t* new_size)
{
    size_t count = 0;
    for (size_t i = 0; i < size; i++) {
        const int last_digit = abs(arr[i]) % 10;
        if (!(last_digit % 2 != 0 && arr[i] % 3 == 0)) {
            count++;
        }
    }

    *new_size = count;
    if (count == 0) {
        return NULL;
    }

    int* res = create_array(count);
    size_t j = 0;
    for (size_t i = 0; i < size; i++) {
        const int last_digit = abs(arr[i]) % 10;
        if (!(last_digit % 2 != 0 && arr[i] % 3 == 0)) {
            res[j++] = arr[i];
        }
    }
    return res;
}

int* build_array_a(const int* arr, const size_t size)
{
    int* res = create_array(size);
    for (size_t i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            res[i] = arr[i] + (int)i;
        } else {
            res[i] = arr[i] - (int)i;
        }
    }
    return res;
}