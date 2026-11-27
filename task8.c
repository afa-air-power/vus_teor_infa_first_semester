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

/* Приводит один UTF-8 символ к нижнему регистру и сдвигает указатель. */
static unsigned int lower_codepoint(const char **p)
{
    unsigned char c = (unsigned char)**p;
    unsigned int cp;

    if (c < 0x80)
    {
        (*p)++;
        if (c >= 'A' && c <= 'Z')
            return c + ('a' - 'A');
        return c;
    }

    if ((c & 0xE0) == 0xC0)
    {
        cp = ((unsigned int)(c & 0x1F) << 6) |
             ((unsigned int)((unsigned char)(*p)[1] & 0x3F));
        (*p) += 2;
    }
    else if ((c & 0xF0) == 0xE0)
    {
        cp = ((unsigned int)(c & 0x0F) << 12) |
             ((unsigned int)((unsigned char)(*p)[1] & 0x3F) << 6) |
             ((unsigned int)((unsigned char)(*p)[2] & 0x3F));
        (*p) += 3;
    }
    else if ((c & 0xF8) == 0xF0)
    {
        cp = ((unsigned int)(c & 0x07) << 18) |
             ((unsigned int)((unsigned char)(*p)[1] & 0x3F) << 12) |
             ((unsigned int)((unsigned char)(*p)[2] & 0x3F) << 6) |
             ((unsigned int)((unsigned char)(*p)[3] & 0x3F));
        (*p) += 4;
    }
    else
    {
        (*p)++;
        return c;
    }

    /* Кириллица: А-Я и Ё. */
    if (cp >= 0x0410 && cp <= 0x042F)
        return cp + 0x20;
    if (cp == 0x0401)
        return 0x0451;

    return cp;
}

static int to_lower_codes(const char *src, unsigned int *codes)
{
    int count = 0;

    while (*src != '\0' && count < MAX_WORD)
        codes[count++] = lower_codepoint(&src);

    return count;
}

int is_palindrome(const char *word, int len)
{
    unsigned int codes[MAX_WORD];
    int count;
    int i;

    (void)len;
    count = to_lower_codes(word, codes);

    for (i = 0; i < count / 2; i++)
        if (codes[i] != codes[count - 1 - i])
            return 0;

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
