#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_VAL (-20)
#define MAX_VAL 20

/**
 * @brief Варианты заполнения матрицы.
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
 * @brief Выделение памяти под двумерный массив n x m.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 * @return Указатель на матрицу.
 */
int** create_matrix(const size_t rows, const size_t cols);

/**
 * @brief Освобождение памяти двумерного массива.
 * @param mat Матрица.
 * @param rows Количество строк.
 */
void free_matrix(int** mat, const size_t rows);

/**
 * @brief Копирование матрицы.
 * @param src Исходная матрица.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 * @return Копия матрицы.
 */
int** copy_matrix(int* const* src, const size_t rows, const size_t cols);

/**
 * @brief Ручное заполнение матрицы.
 * @param mat Матрица.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 */
void fill_manual(int** mat, const size_t rows, const size_t cols);

/**
 * @brief Заполнение матрицы случайными числами.
 * @param mat Матрица.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 */
void fill_random(int** mat, const size_t rows, const size_t cols);

/**
 * @brief Печать матрицы на экран.
 * @param mat Матрица.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 */
void print_matrix(int* const* mat, const size_t rows, const size_t cols);

/**
 * @brief Замена максимального элемента каждого столбца нулём.
 * @param mat Матрица.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 */
void replace_col_max_with_zero(int** mat, const size_t rows, const size_t cols);

/**
 * @brief Вставка первой строки после всех строк, содержащих максимальный по модулю элемент.
 * @param mat Исходная матрица.
 * @param rows Исходное количество строк.
 * @param cols Количество столбцов.
 * @param new_rows Указатель для записи нового числа строк.
 * @return Новая матрица.
 */
int** insert_first_after_max_abs(int* const* mat, const size_t rows, const size_t cols, size_t* new_rows);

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

    const int n = input_int("Enter rows n (n > 0): ");
    const int m = input_int("Enter cols m (m > 0): ");
    if (n <= 0 || m <= 0) {
        printf("Input error\n");
        return EXIT_FAILURE;
    }
    const size_t rows = (size_t)n;
    const size_t cols = (size_t)m;

    int** mat = create_matrix(rows, cols);
    if (mode == FILL_MANUAL) {
        fill_manual(mat, rows, cols);
    } else {
        fill_random(mat, rows, cols);
    }

    printf("Source matrix:\n");
    print_matrix(mat, rows, cols);

    int** task1_mat = copy_matrix(mat, rows, cols);
    replace_col_max_with_zero(task1_mat, rows, cols);
    printf("Task 1 (max in each column replaced with 0):\n");
    print_matrix(task1_mat, rows, cols);

    size_t res_rows = 0;
    int** task2_mat = insert_first_after_max_abs(mat, rows, cols, &res_rows);
    printf("Task 2 (insert first row after rows with max |elem|):\n");
    print_matrix(task2_mat, res_rows, cols);

    free_matrix(task1_mat, rows);
    free_matrix(task2_mat, res_rows);
    free_matrix(mat, rows);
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

int** create_matrix(const size_t rows, const size_t cols)
{
    int** mat = (int**)malloc(rows * sizeof(int*));
    if (mat == NULL) {
        printf("Memory allocation error\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < rows; i++) {
        mat[i] = (int*)malloc(cols * sizeof(int));
        if (mat[i] == NULL) {
            printf("Memory allocation error\n");
            exit(EXIT_FAILURE);
        }
    }
    return mat;
}

void free_matrix(int** mat, const size_t rows)
{
    if (mat == NULL) {
        return;
    }
    for (size_t i = 0; i < rows; i++) {
        free(mat[i]);
    }
    free(mat);
}

int** copy_matrix(int* const* src, const size_t rows, const size_t cols)
{
    int** dst = create_matrix(rows, cols);
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            dst[i][j] = src[i][j];
        }
    }
    return dst;
}

void fill_manual(int** mat, const size_t rows, const size_t cols)
{
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            printf("mat[%zu][%zu]: ", i, j);
            mat[i][j] = input_int(NULL);
        }
    }
}

void fill_random(int** mat, const size_t rows, const size_t cols)
{
    srand((unsigned int)time(NULL));
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            mat[i][j] = MIN_VAL + rand() % (MAX_VAL - MIN_VAL + 1);
        }
    }
}

void print_matrix(int* const* mat, const size_t rows, const size_t cols)
{
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            printf("%4d", mat[i][j]);
        }
        printf("\n");
    }
}

void replace_col_max_with_zero(int** mat, const size_t rows, const size_t cols)
{
    for (size_t j = 0; j < cols; j++) {
        size_t max_row = 0;
        for (size_t i = 1; i < rows; i++) {
            if (mat[i][j] > mat[max_row][j]) {
                max_row = i;
            }
        }
        mat[max_row][j] = 0;
    }
}

int** insert_first_after_max_abs(int* const* mat, const size_t rows, const size_t cols, size_t* new_rows)
{
    int max_abs = 0;
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (abs(mat[i][j]) > max_abs) {
                max_abs = abs(mat[i][j]);
            }
        }
    }

    size_t matches = 0;
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (abs(mat[i][j]) == max_abs) {
                matches++;
                break;
            }
        }
    }

    *new_rows = rows + matches;
    int** res = create_matrix(*new_rows, cols);
    size_t dst_row = 0;

    for (size_t i = 0; i < rows; i++) {
        int has_max = 0;
        for (size_t j = 0; j < cols; j++) {
            res[dst_row][j] = mat[i][j];
            if (abs(mat[i][j]) == max_abs) {
                has_max = 1;
            }
        }
        dst_row++;

        if (has_max) {
            for (size_t j = 0; j < cols; j++) {
                res[dst_row][j] = mat[0][j];
            }
            dst_row++;
        }
    }

    return res;
}