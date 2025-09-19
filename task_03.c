// Напишите функцию, которая на вход принимает строку, состоящую из букв нижнего регистра, 
// а на выход возвращает boolean, который отвечает, является ли данная строка палиндромом или нет.
// Палиндром — слово или текст, одинаково читающееся в обоих направлениях.
// Предложите и реализуйте тесты для данной функции.


#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool polyndrome_check(const char *str);
void run_tests();

int main() {

    printf("Введите 0 для использования атоматических тестов и 1 для ручного тестированя.\n");
    char c = getchar();
    getchar();
    if (c == '0') {
        run_tests();
    } else if (c == '1') {
        char input_word[100] = "";
        printf("Введите строку\n");
        scanf("%99s", input_word);
        printf("Вы ввели: \"%s\"\n", input_word);

        if (polyndrome_check(input_word)) {
            printf("%s - полиндром\n", input_word);
        } else {
            printf("%s - не полиндром\n", input_word);
        }
    } else {
        printf("Неверный ввод!\n");
    }

    return 0;
}

bool polyndrome_check(const char *str) {
    int length = strlen(str);
    for (int index = 0; index < length/2; index++) {
        if (str[index] != str[length - index - 1]) {
            return false;
        }
    }
    return true;
}

void run_tests() {
    const char *tests[] = {"", "a", "aa", "aba", "ab", "abc"};
    bool expected_result[] = {true, true, true, true, false, false};

    int num_tests = sizeof(tests) / sizeof(tests[0]);

    for (int index = 0; index < num_tests; index++) {
        bool result = polyndrome_check(tests[index]);
        if (result == expected_result[index]) {
            printf("Тест \"%s\" пройден успешно. Значение %s совпадает с ожидаемым %s\n", tests[index],  result ? "true" : "false", expected_result[index] ? "true" : "false");
        } else {
            printf("Тест \"%s\" не пройден. Значение %s не совпадает с ожидаемым %s\n", tests[index],  result ? "true" : "false", expected_result[index] ? "true" : "false");
        }
    }
}

