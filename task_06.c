// Нужно найти самое часто встречающееся слово в тексте. Текст должен содержать не
// более 1000 символов. Вывод должен быть в UPPER CASE (верхний регистр). Написать
// соответствующую функцию. Предложите и реализуйте тесты для данной функции

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_UNIQUE_WORDS 300
#define MAX_TEXT_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count;

int open_file_check (FILE *file, const char *file_name);
int emptiness_check (FILE *file);
int symbol_count_check(FILE *file);
void to_upper_case(char *str);
bool existence_check(int unique_words_counter, char *temp_word, word_count words[]);
void add_word(int *unique_words_counter, word_count words[], char *temp_word);
int find_max_count(word_count words[], int count);
void print_all_most_frequent_words(word_count words[], int count, int max_count);
bool is_letter(unsigned char ch) ;
void clean_word(char *str);
void find_most_frequent_words(FILE *input_file);

int main() {
    
    const char *test_files[] = {
        "task_06_test_01.txt",
        "task_06_test_02.txt",
        "task_06_test_03.txt",
        "task_06_test_04.txt",
        "task_06_test_05.txt",
        "task_06_test_06.txt",
        "task_06_test_07.txt",
        "task_06_test_08.txt",
        "task_06_test_09.txt",
        "task_06_test_10.txt"
    };

    const char *test_descriptions[] = {
        "Повтор одного слова: \"dog cat dog\"",
        "Два слова с одинаковой частотой: \"apple orange apple orange\"",
        "Уникальные слова: \"sun moon star\"",
        "Обработка пунктуации: \"dog, cat. dog! cat?\"",
        "Слова с апострофами и тире: \"don't can't can't red-blue red-blue red-blue\"",
        "Только спецсимволы: \"1214 !!!! @@#@###@@#@ \"\"\" ' --- ```\"",
        "Русские слова: \"котопес кот пес котопес кот пес котопес\"",
        "Слово \"тысяча\" повторяется 77 раз + пробелы (ровно 1000 символов)",
        "Слово \"тысяча\" повторяется 78 раз + пробелы (1001 символ — превышение)",
        "Файл пуст"
    };

    int num_tests = sizeof(test_files) / sizeof(test_files[0]);
    for (int i = 0; i < num_tests; i++) {

        printf("=== Тест %d: %s ===\n", i + 1, test_files[i]);
        printf("Описание: %s\n", test_descriptions[i]);

        FILE *input_file = fopen(test_files[i], "r");
        if (open_file_check(input_file, test_files[i])) {
            continue;
        }
        if (emptiness_check(input_file)) {
            fclose(input_file);
            continue;
        }
        if (symbol_count_check(input_file)) {
            fclose(input_file);
            continue;
        }

        find_most_frequent_words(input_file);
        printf("\n");
    }

    return 0;
}

//////////////////////////////////////////////////////////////////////////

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
        printf("Файл пуст\n\n");
        return 1;
    }
    ungetc(ch, file); 
    return 0;
}

void to_upper_case(char *str) {
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

bool existence_check(int unique_words_counter, char *temp_word, word_count words[]) {
    for (int i = 0; i < unique_words_counter; i++) {
        if (strcmp(words[i].word, temp_word) == 0) {
            words[i].count++;
            return true;
        }
    }
    return false;
}

void add_word(int *unique_words_counter, word_count words[], char *temp_word) {
    strcpy(words[*unique_words_counter].word, temp_word);
    words[*unique_words_counter].count = 1;
    (*unique_words_counter)++;
}

int find_max_count(word_count words[], int count) {
    int max_count = 0;
    for (int i = 0; i < count; i++) {
        if (words[i].count > max_count) {
            max_count = words[i].count;
        }
    }
    return max_count;
}

void print_all_most_frequent_words(word_count words[], int count, int max_count) {

    printf("Слова с максимальной частотой (%d раз):\n", max_count);
    for (int i = 0; i < count; i++) {
        if (words[i].count == max_count) {
            printf("%s\n", words[i].word);
        }
    }
}

bool is_letter(unsigned char ch) {
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
        return true;
    } else if (ch >= 128) {
        return true;
    } else {
        return false;
    }
}

void clean_word(char *str) {
    int write_index = 0;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)str[i];
        if (is_letter(ch)) {
            str[write_index++] = ch;
        } else if ((ch == '\'' || ch == '-') && i > 0 && i < length - 1) {
            str[write_index++] = ch;
        }

    }
    str[write_index] = '\0';
    
    if (strlen(str) == 1 && (str[0] == '-' || str[0] == '\'')) {
        str[0] = '\0';
    }
}

void find_most_frequent_words(FILE *input_file) {
    word_count words[MAX_UNIQUE_WORDS];
    int unique_words_counter = 0;
    char temp_word[MAX_WORD_LENGTH];

    while (fscanf(input_file, "%99s", temp_word) == 1) {

        clean_word(temp_word);
        if (strlen(temp_word) == 0) continue;
        to_upper_case(temp_word);
        if (!existence_check(unique_words_counter, temp_word, words)) {
            if (unique_words_counter < MAX_UNIQUE_WORDS) {
                add_word(&unique_words_counter, words, temp_word);
            }
        }
    }

    fclose(input_file);

    int max_count = find_max_count(words, unique_words_counter); // Поиск самого частого слова
    if (max_count > 0) {
        print_all_most_frequent_words(words, unique_words_counter, max_count);
    } else {
        printf("В тексте не найдено ни одного слова.\n");
    }
}

int symbol_count_check(FILE *file) {
    int count = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        count++;
        if (count > MAX_TEXT_SIZE) {
            printf("Текстовый файл превысил максимальный размер по количеству символов: %d.\n\n", MAX_TEXT_SIZE);
            return 1;
        }
    }

    rewind(file);
    return 0;
}