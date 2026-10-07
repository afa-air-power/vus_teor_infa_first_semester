// Created by afa on 03.09.2026.
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char str[1000];
char answ[1000][1000];

// Проверка, является ли подстрока str[i..j] палиндромом
int is_palindrome(int i, int j) {
    while (i < j) {
        if (str[i] != str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Компаратор для qsort (лексикографическое сравнение строк)
int cmp(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

// Проверка, является ли символ разделителем
int is_separator(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == ',' ||
           c == '.' || c == '!' || c == '?' || c == ';' || c == ':';
}

int main() {
    // Приветствие
    printf("========================================\n");
    printf("  Поиск слов-палиндромов в строке\n");
    printf("========================================\n\n");
    printf("Программа находит все слова-палиндромы\n");
    printf("(слова, читающиеся одинаково слева направо\n");
    printf("и справа налево), сортирует их по алфавиту\n");
    printf("и выводит без повторов.\n\n");
    printf("Разделители: пробел, табуляция, запятая,\n");
    printf("точка, !, ?, ;, :\n\n");

    // Ввод строки
    printf("Введите строку:\n> ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        printf("Ошибка чтения строки!\n");
        return 1;
    }

    int len = strlen(str);
    int i = 0, cnt = 0;

    // Разбиение строки на слова и поиск палиндромов
    for (int j = 0; j <= len; j++) {
        if (is_separator(str[j]) || str[j] == '\0') {
            if (j > i) {
                if (is_palindrome(i, j - 1)) {
                    int k;
                    for (k = 0; k < j - i; k++) {
                        answ[cnt][k] = str[i + k];
                    }
                    answ[cnt][k] = '\0';
                    cnt++;
                }
            }
            i = j + 1;
        }
    }

    // Проверка: найдены ли палиндромы
    if (cnt == 0) {
        printf("\n--- Результат ---\n");
        printf("Слов-палиндромов в строке не найдено. :(\n");
        return 0;
    }

    // Сортировка палиндромов по алфавиту
    qsort(answ, cnt, sizeof(answ[0]), cmp);

    // Вывод результатов
    printf("\n--- Результат ---\n");
    printf("Найдено слов-палиндромов: %d\n", cnt);
    printf("Отсортированный список уникальных палиндромов:\n\n");

    int unique_cnt = 0;
    for (int k = 0; k < cnt; k++) {
        if (k == 0 || strcmp(answ[k], answ[k - 1]) != 0) {
            printf("  %d) %s\n", ++unique_cnt, answ[k]);
        }
    }

    if (unique_cnt < cnt) {
        printf("\n(повторов удалено: %d)\n", cnt - unique_cnt);
    }

    printf("\nГотово! Найдено уникальных палиндромов: %d\n", unique_cnt);

    return 0;
}