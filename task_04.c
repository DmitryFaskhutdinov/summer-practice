//Написать функцию, которая будет удалять из массива дубликаты элементов, и в конце
//работы вернёт новую длину массива.
//Предложите и реализуйте тесты для данной функции

#include <stdio.h>
#include <stdbool.h>

#define MAX_ARR 16

void run_test(char* test, int test_size);
int remove_duplicates(char* array, int size);
void print_arr(char arr[], int size);

int main() {

    char main_array[MAX_ARR] = {};
    int arr_size = 0;

    printf("Введите 0 для использования автоматических тестов и 1 для ручного тестированя.\n");
    char c;
    scanf(" %c", &c);
    
    if (c == '0') {
        // автоматические тесты
        char test1[1] = {};
        int test1_size = 0;
        printf("Тест 1: пустой массив\n");
        run_test(test1, test1_size);
        printf("\n");
        
        char test2[] = {'A'};
        int test2_size = sizeof(test2) / sizeof(test2[0]);
        printf("Тест 2: единственный элемент\n");
        run_test(test2, test2_size);
        printf("\n");

        char test3[] = {'A', 'B', 'C', 'D'};
        int test3_size = sizeof(test3) / sizeof(test3[0]);
        printf("Тест 3: только уникальные элементы\n");
        run_test(test3, test3_size);       
        printf("\n");

        char test4[] = {'1', '2', 'A', 'A', 'B', 'A', 'C', 'B', '1', '2', 'a', 'a', 'b', 'a', 'c', 'b'};
        int test4_size = sizeof(test4) / sizeof(test4[0]);
        printf("Тест 4: комбинированный тест\n");
        run_test(test4, test4_size);
        printf("\n");

    } else if (c == '1') {
        printf("Введите массив символов в виде строки через пробел, не превышая %d\n", MAX_ARR);
        char temp;

        while (scanf(" %c", &temp) == 1) {
            main_array[arr_size] = temp;
            arr_size++;

            if (arr_size > MAX_ARR) {
                printf("Превышен максимальный размер массива %d!\n", MAX_ARR);
                return 1;
            }

            if (getchar() == '\n') break;
        }

        printf("Ваш массив:\n");
        print_arr(main_array, arr_size);
        int new_size = remove_duplicates(main_array, arr_size);
        printf("Обработанный массив:\n");
        print_arr(main_array, new_size);

    } else {
        printf("Неверный ввод!\n");
    }
}

void run_test(char* test, int test_size) {
    print_arr(test, test_size);
    int new_test_size = remove_duplicates(test, test_size);
    printf("После удаления дубликатов\n");
    print_arr(test, new_test_size);
}

void print_arr(char arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%c ", arr[i]);
    }
    printf("\nКоличество элементов %d\n", size);

}

int remove_duplicates(char* array, int size) {
    if (size == 0) return 0;

    int unique_size = 0;

    for (int i = 0; i < size; i++) {
        bool is_duplicate = false;

        for (int j = 0; j < unique_size; j++) {
            if (array[i] == array[j]) {
                is_duplicate = true;
                break;
            }
        }

        if (!is_duplicate) {
            array[unique_size] = array[i];
            unique_size++;
        }
    }

    return unique_size;
}