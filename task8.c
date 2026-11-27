#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR 1024
#define MAX_WORDS 500
#define MAX_WORD 64

/*
 * Лабораторная работа №8, вариант №25.
 * Выделить из строки все неповторяющиеся слова-палиндромы
 * и напечатать их в алфавитном порядке.
 */

int is_word_char(unsigned char c)
{
    return isalnum(c) || c >= 0x80;
}

int is_palindrome(const char *word, int len)
{
    int i = 0;
    int j = len - 1;

    while (i < j)
    {
        if (tolower((unsigned char)word[i]) !=
            tolower((unsigned char)word[j]))
            return 0;
        i++;
        j--;
    }

    return 1;
}

int compare_words(const void *a, const void *b)
{
    return strcmp((const char *)a, (const char *)b);
}

int main(void)
{
    char str[MAX_STR];
    char words[MAX_WORDS][MAX_WORD];
    int count = 0;
    int i, j;
    int len;
    int unique_count = 0;

    printf("Введите предложение:\n> ");
    if (fgets(str, sizeof(str), stdin) == NULL)
    {
        printf("Ошибка чтения строки.\n");
        return 1;
    }

    len = (int)strlen(str);
    i = 0;

    while (i < len)
    {
        int start;

        while (i < len && !is_word_char((unsigned char)str[i]))
            i++;

        start = i;

        while (i < len && is_word_char((unsigned char)str[i]))
            i++;

        if (i > start)
        {
            int word_len = i - start;

            if (count >= MAX_WORDS)
                break;

            if (word_len >= MAX_WORD)
                word_len = MAX_WORD - 1;

            for (j = 0; j < word_len; j++)
                words[count][j] = str[start + j];
            words[count][word_len] = '\0';

            if (is_palindrome(words[count], word_len))
                count++;
        }
    }

    if (count == 0)
    {
        printf("\nСлов-палиндромов не найдено.\n");
        return 0;
    }

    qsort(words, (size_t)count, sizeof(words[0]), compare_words);

    printf("\nНеповторяющиеся слова-палиндромы в алфавитном порядке:\n");
    for (i = 0; i < count; i++)
    {
        if (i == 0 || strcmp(words[i], words[i - 1]) != 0)
        {
            unique_count++;
            printf("  %d) %s\n", unique_count, words[i]);
        }
    }

    printf("\nВсего найдено: %d\n", unique_count);
    return 0;
}
