//Характеристикой столбца целочисленной матрицы назовем сумму модулей его
//отрицательных нечетных элементов. Переставляя столбцы заданной матрицы,
//расположить их в соответствии с ростом характеристик

#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int get_rows_cols(int* rows, int* cols);
int allocate_memory(int*** matrix, int rows, int cols);
int get_matrix_values(int** matrix, int rows, int cols);
void print_matrix(int** matrix, int rows, int cols);
void free_memory(int** matrix, int rows);

int calc_cols_characteristic(int** matrix, int rows, int col_num);
void sort_cols(int** matrix, int rows, int cols);

int main() {

    int rows, cols;
    if (get_rows_cols(&rows, &cols) != 0) return 1;

    int** matrix = NULL;
    int alloc_res = allocate_memory(&matrix, rows, cols);
    if (alloc_res == 1) {
        return 1;
    } else if (alloc_res == 2) {
        free_memory(matrix, rows);
        return 1;
    }

    if (get_matrix_values(matrix, rows, cols) != 0) {
        free_memory(matrix, rows);
        return 1;
    }
    printf("Введенная матрица:\n");
    print_matrix(matrix, rows, cols);
    sort_cols(matrix, rows, cols);
    printf("Сортированная по характеристикам матрица:\n");
    print_matrix(matrix, rows, cols);
    free_memory(matrix, rows);
}

int get_rows_cols(int* rows, int* cols) {
    printf("Чтобы задать матрицу введите количество строк и столбцов не превышающих %d и %d соответственно!\n", MAX_ROWS, MAX_COLS);

    if (scanf("%d %d", rows, cols) != 2) {
        printf("Ошибка: введите два целых числа для количества строк и столбцов!\n");
        return 1;
    }

    if (*rows <= 0 || *cols <= 0 || *rows > MAX_ROWS || *cols > MAX_COLS) {
        printf("Ошибка: количество строк и столбцов должно быть положительным и не превышать %d строк и %d столбцов!\n", MAX_ROWS, MAX_COLS);
        return 1;
    }

    printf("Вы ввели %d строк и %d столбцов.\n", *rows, *cols);
    return 0;
}

int allocate_memory(int*** matrix, int rows, int cols) {
    *matrix = malloc(rows * sizeof(int*));

    if (*matrix == NULL) {
        printf("Ошибка выделения памяти для строк!\n");
        return 1;
    }

    for (int index = 0; index < rows; index++) {
        (*matrix)[index] = malloc(cols * sizeof(int));
        if ((*matrix)[index] == NULL) {
            printf("Ошибка выделения памяти для столбцов строки %d!\n", index);
            return 2;
        }
    }

    return 0;   
}

int get_matrix_values(int** matrix, int rows, int cols) {
    printf("Введите матрицу пстрочно.\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &matrix[i][j])!= 1) {
                return 1;
            }
        }
    }

    return 0;    
}

void print_matrix(int** matrix, int rows, int cols) {

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void free_memory(int** matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]); // Освобождаем память для каждой строки
    }

    free(matrix); // Освобождаем память для массива указателей на строки
}

int calc_cols_characteristic(int** matrix, int rows, int col_num) {
    int sum = 0;
    for (int row = 0; row < rows; row++) {
        int value = matrix[row][col_num];
        if (value < 0 && value % 2 != 0) {
            sum += abs(value);
        }
    }
    return sum;
}

void sort_cols(int** matrix, int rows, int cols) {

    int* characteristics = malloc(cols * sizeof(int));
    if (characteristics == NULL) {
        printf("Ошибка: не удалось выделить память для массива характеристик.\n");
        return;
    }
    
    //Вычисляем характеристики для каждого столбца в цикле
    for (int col = 0; col < cols; col++) {
        characteristics[col] = calc_cols_characteristic(matrix, rows, col);
    }

    //Пузырьковая сортировка по характеристикам
for (int pass = 0; pass < cols - 1; pass++) {
        for (int current_col = 0; current_col < cols - pass - 1; current_col++) {
            if (characteristics[current_col] > characteristics[current_col + 1]) {
                // Меняем местами характеристики
                int temp_char = characteristics[current_col];
                characteristics[current_col] = characteristics[current_col + 1];
                characteristics[current_col + 1] = temp_char;

                // Меняем местами соответствующие столбцы матрицы
                for (int row = 0; row < rows; row++) {
                    int temp_val = matrix[row][current_col];
                    matrix[row][current_col] = matrix[row][current_col + 1];
                    matrix[row][current_col + 1] = temp_val;
                }
            }
        }
    }
}