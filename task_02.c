// Для двумерного массива M x N, состоящего из единиц, которые обозначают сушу, и
// нулей, обозначающих воду, верните количество островов.
// Остров окружён водой и образован соединением соседних земель по горизонтали и
// вертикали. Вы можете предположить, что все четыре края матрицы окружены водой.
// Примечание. Если островов нет, возвращаем 0. Помечаем острова через 1, а воду
// обозначаем как 0.

#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define VISITED -1
#define LAND 1
#define SEA 0
const int VALID_ELEMS[] = {SEA, LAND};


int get_rows_cols(int* rows, int* cols);
int allocate_memory(int*** matrix, int rows, int cols);
int is_valid(int value);
void print_valid_elems(void);
int get_matrix_values(int** matrix, int rows, int cols);
void recursive_search(int** matrix, int i, int j, int rows, int cols);
int count_islands(int** matrix, int rows, int cols);
void print_matrix(int** matrix, int rows, int cols);
void free_memory(int** matrix, int rows);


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

    print_matrix(matrix, rows, cols);
    int islands = count_islands(matrix, rows, cols);
    printf("Количество островов: %d\n", islands);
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

int is_valid(int value) {
    int count = sizeof(VALID_ELEMS) / sizeof(VALID_ELEMS[0]);
    for (int i = 0; i < count; i++) {
        if (value == VALID_ELEMS[i]) return 1;
    }
    return 0;
}

void print_valid_elems(void) {
    int count = sizeof(VALID_ELEMS) / sizeof(VALID_ELEMS[0]);
    for (int i = 0; i < count; i++) {
        printf("%d", VALID_ELEMS[i]);
        if (i < count - 1) {
            printf(", ");
        }
    }
}

int get_matrix_values(int** matrix, int rows, int cols) {
    printf("Введите значения построчно для матрицы данного размера. Допустимы ");
    print_valid_elems();
    printf(".\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &matrix[i][j])!= 1 || !is_valid(matrix[i][j])) {
                printf("Ошибка: вы ввели значения, отличные от ");
                print_valid_elems();
                printf(".\n");
                return 1;
            }
        }
    }

    return 0;    
}

void print_matrix(int** matrix, int rows, int cols) {
    printf("Введенная матрица:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void recursive_search(int** matrix, int i, int j, int rows, int cols) {
    if (i < 0 || i >= rows || j < 0 || j >= cols || matrix[i][j] != LAND) return;
    matrix[i][j] = VISITED;
    recursive_search(matrix, i + 1, j, rows, cols);
    recursive_search(matrix, i - 1, j, rows, cols);
    recursive_search(matrix, i, j + 1, rows, cols);
    recursive_search(matrix, i, j - 1, rows, cols);
}

int count_islands(int** matrix, int rows, int cols) {
    int count = 0;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == LAND) {
                recursive_search(matrix, i, j, rows, cols);
                count++;
            }
        }
    }

    //print_matrix(matrix, rows, cols); //отладочный оператор
    return count;
}

void free_memory(int** matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]); // Освобождаем память для каждой строки
    }

    free(matrix); // Освобождаем память для массива указателей на строки
}
