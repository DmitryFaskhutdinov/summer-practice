#include <stdio.h>
#include <stdlib.h>

#define MAX_SYMBOLS 1283773 //до 1 283 774
const char *input_file_name = "task_0201.txt";

int open_file_check(FILE *file, const char *file_name);
int emptiness_check(FILE *file);
char *remove_leading_zeroes(char *str);
void print_and_reset_number(char *num, int *index, int *flag);

int main() {
    FILE *input_file = fopen(input_file_name, "r");
    if (open_file_check(input_file, input_file_name)) return 1;
    if (emptiness_check(input_file)) return 1;

    int ch;
    int char_counter = 0;
    int printed_any_number = 0;

    int number_index = 0;
    char *number = malloc(MAX_SYMBOLS + 1);
    if (number == NULL) {
        printf("Ошибка выделения памяти для числового массива!\n");
        return 1;
    }

    while ((ch = fgetc(input_file)) != EOF) {
        char_counter++;
        if (char_counter > MAX_SYMBOLS) {
            printf("Превышено максимальное количество символов %d во входном потоке, программа завершена.\n", MAX_SYMBOLS);
            free(number);
            fclose(input_file);
            return 1;
        }

        if ((ch >= '0' && ch <= '9') || (ch == ' ')) {
            if (ch != ' ') {
                number[number_index++] = ch;
            } else if (number_index > 0) {
                print_and_reset_number(number, &number_index, &printed_any_number);
            }
        } else {
            if (number_index > 0) {
                print_and_reset_number(number, &number_index, &printed_any_number);
            }
            
            printf("Недопустимый символ '%c' в позиции: %d\n", ch, char_counter);
            free(number);
            fclose(input_file);
            return 1;
        }
    }

    if (number_index > 0) {
        print_and_reset_number(number, &number_index, &printed_any_number);
    }

    if (!printed_any_number) {
        printf("Во входном файле отсутствуют числа\n");
    }
   

    free(number);
    fclose(input_file);
    return 0;
}

int open_file_check(FILE *file, const char *file_name) {
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\": \n", file_name);
        perror(""); 
        return 1;
    }
    return 0;
}

int emptiness_check(FILE *file) {
    int ch = fgetc(file);
    if (ch == EOF) {
        printf("Файл пуст\n");
        return 1;
    }
    ungetc(ch, file); 
    return 0;
}

char *remove_leading_zeroes(char *str) {
    int i = 0;
    while (str[i] == '0' && str[i + 1] != '\0') i++;
    return str + i;
}

void print_and_reset_number(char *num, int *index, int *flag) {
    num[*index] = '\0';
    printf("%s\n", remove_leading_zeroes(num));
    *index = 0;
    *flag = 1;
}