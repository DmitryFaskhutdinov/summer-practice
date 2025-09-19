// Вам дан большой текстовый файл, в котором содержатся слова. Необходимо написать
// код, который позволит найти минимальное расстояние между любыми двумя словами.
// Порядок этих 2-х слов не важен.

#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>

const char *input_file_name = "input.txt";
const int max_int = INT_MAX; 

char input_word1[100] = "";
char input_word2[100] = "";
int pos_word1 = -1;
int pos_word2 = -1;
int min_distance = max_int;

void read_input_words(char *word1, char *word2);
void print_results(const char *word1, const char *word2, int pos1, int pos2, int final_distance); 
void process_equal_words(FILE *file, const char *user_word, int *pos1, int *pos2, int *words_distance);
void process_different_words(FILE *file, const char *user_word1, const char *user_word2, int *pos1, int *pos2, int *words_distance);
int open_file_check (FILE *file, const char *file_name);
int emptiness_check (FILE *file);
int two_words_check(FILE *file);
int calculate_min_distance(int pos1, int pos2, int current_min_distance);

int main(void) {

    read_input_words(input_word1, input_word2);

    FILE *input_file = fopen(input_file_name, "r");

    if (open_file_check(input_file, input_file_name)) return 1;
    if (emptiness_check(input_file)) return 1;
    if (two_words_check(input_file)) return 1;
    
    if (strcasecmp(input_word1, input_word2) == 0) {
        process_equal_words(input_file, input_word1, &pos_word1, &pos_word2, &min_distance);
    } else {
        process_different_words(input_file, input_word1, input_word2, &pos_word1, &pos_word2, &min_distance);
    }

    print_results(input_word1, input_word2, pos_word1, pos_word2, min_distance);

    fclose(input_file);
    return 0;

}

void process_different_words(FILE *file, const char *user_word1, const char *user_word2, int *pos1, int *pos2, int *words_distance) {
    char file_word[100] = "";
    int position = 0;
    while (fscanf(file, "%99s", file_word) == 1) {
        if (strcasecmp(file_word, user_word1) == 0) {
            *pos1 = position;
            if (*pos2 != -1) {
            *words_distance = calculate_min_distance(*pos1, *pos2, *words_distance);
            }
        } else if (strcasecmp(file_word, user_word2) == 0) {
            *pos2 = position;
            if (*pos1 != -1) {
            *words_distance = calculate_min_distance(*pos1, *pos2, *words_distance);
            }
        }
        position ++;
    }
}

void process_equal_words(FILE *file, const char *user_word, int *pos1, int *pos2, int *words_distance) {
    char file_word[100] = "";
    int position = 0;
    while (fscanf(file, "%99s", file_word) == 1) {
        if (strcasecmp(file_word, user_word) == 0) {
            *pos2 = *pos1;
            *pos1 = position;
            if (*pos2 != -1) {
            *words_distance = calculate_min_distance(*pos1, *pos2, *words_distance);
            }
        } 
        position ++;
    }
}

void print_results(const char *word1, const char *word2, int pos1, int pos2, int final_distance) {
    if ((pos2 != -1) && (pos1 != -1)) {
        printf("Минимальное расстояние между словами \"%s\" и \"%s\" - %d.\n" , word1, word2, final_distance);
    } else if ((pos2 == -1) && (pos1 == -1)) {
        printf("Слова \"%s\" и \"%s\" не найдены в файле.\n" , word1, word2);
    } else if (pos1 == -1) {
        printf("Найдено только одно слово \"%s\". Поиск минимального расстояния не возможен.\n", word2);
    } else if (pos2 == -1) {
        printf("Найдено только одно слово \"%s\". Поиск минимального расстояния не возможен.\n", word1);
    } 
}

int calculate_min_distance(int pos1, int pos2, int current_min_distance) {
    int distance = abs(pos1- pos2) - 1;
    if (distance < current_min_distance) {
        current_min_distance = distance;
    }
    return current_min_distance;
}

void read_input_words(char *word1, char *word2) {
    printf("Введите два слова длиной не более 99 символов: \n");
    scanf("%99s %99s", word1, word2); 
    printf("Вы ввели: \"%s\" и \"%s\"\n", word1, word2);
}

int open_file_check (FILE *file, const char *file_name) {
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\": \n", file_name);
        perror(""); 
        return 1;
    }
    return 0;
}

int emptiness_check (FILE *file) {
    int ch = fgetc(file);
    if (ch == EOF) {
        printf("Файл пуст\n");
        return 1;
    }
    ungetc(ch, file); 
    return 0;
}

int two_words_check(FILE *file) {
    char check_word1[100] = "";
    char check_word2[100] = "";
    if (fscanf(file, "%99s %99s", check_word1, check_word2) != 2) {
        printf("Файл содержит только одно слово\n");
        return 1;
    }
    rewind(file);
    return 0;
}