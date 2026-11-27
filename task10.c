#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORDS 128
#define MAX_WORD 64

/*
 * Лабораторная работа №10, вариант №25.
 * Скопировать из файла F1 в файл F2 все строки, в которых есть
 * слова, повторяющиеся заданное число раз. В конец каждой строки
 * дописать количество символов в слове максимальной длины.
 */

int is_word_char(unsigned char c)
{
    return isalnum(c) || c >= 0x80;
}

int utf8_length(const char *s)
{
    int len = 0;

    while (*s != '\0')
    {
        if (((unsigned char)*s & 0xC0) != 0x80)
            len++;
        s++;
    }

    return len;
}

void to_lower_copy(const char *src, char *dst, int size)
{
    int i = 0;

    while (src[i] != '\0' && i < size - 1)
    {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }

    dst[i] = '\0';
}

int split_words(const char *line, char words[][MAX_WORD], int max_words)
{
    int count = 0;
    int i = 0;

    while (line[i] != '\0' && count < max_words)
    {
        int start;
        int len;

        while (line[i] != '\0' && !is_word_char((unsigned char)line[i]))
            i++;

        start = i;

        while (line[i] != '\0' && is_word_char((unsigned char)line[i]))
            i++;

        len = i - start;
        if (len == 0)
            break;
        if (len >= MAX_WORD)
            len = MAX_WORD - 1;

        strncpy(words[count], line + start, (size_t)len);
        words[count][len] = '\0';
        count++;
    }

    return count;
}

int has_repeated_word(char words[][MAX_WORD], int count, int target)
{
    int i, j;

    for (i = 0; i < count; i++)
    {
        int same = 0;

        for (j = 0; j < count; j++)
        {
            char left[MAX_WORD];
            char right[MAX_WORD];

            to_lower_copy(words[i], left, MAX_WORD);
            to_lower_copy(words[j], right, MAX_WORD);

            if (strcmp(left, right) == 0)
                same++;
        }

        if (same == target)
            return 1;
    }

    return 0;
}

int max_word_length(char words[][MAX_WORD], int count)
{
    int i;
    int max_len = 0;

    for (i = 0; i < count; i++)
    {
        int len = utf8_length(words[i]);

        if (len > max_len)
            max_len = len;
    }

    return max_len;
}

int main(void)
{
    char line[MAX_LINE];
    char words[MAX_WORDS][MAX_WORD];
    FILE *fin;
    FILE *fout;
    int target;
    int lines_in = 0;
    int lines_out = 0;

    printf("Введите число повторений слова в строке: ");
    if (scanf("%d", &target) != 1 || target < 1 || target > MAX_WORDS)
    {
        printf("Ошибка: неверное число повторений.\n");
        return 1;
    }

    fin = fopen("task10f1.txt", "r");
    if (fin == NULL)
    {
        printf("Ошибка: не удалось открыть task10f1.txt.\n");
        return 1;
    }

    fout = fopen("task10f2.txt", "w");
    if (fout == NULL)
    {
        printf("Ошибка: не удалось открыть task10f2.txt.\n");
        fclose(fin);
        return 1;
    }

    while (fgets(line, sizeof(line), fin) != NULL)
    {
        int count;
        int len;

        lines_in++;
        line[strcspn(line, "\r\n")] = '\0';

        count = split_words(line, words, MAX_WORDS);
        if (count == 0)
            continue;

        if (has_repeated_word(words, count, target))
        {
            len = max_word_length(words, count);
            fprintf(fout, "%s %d\n", line, len);
            lines_out++;
        }
    }

    fclose(fin);
    fclose(fout);

    printf("Обработано строк: %d\n", lines_in);
    printf("Скопировано строк: %d\n", lines_out);
    printf("Результат записан в task10f2.txt.\n");

    return 0;
}
