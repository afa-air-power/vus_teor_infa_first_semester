#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Лабораторная работа №1, вариант №25.
 * Определить, является ли палиндромом дробная часть
 * действительного числа, имеющего до четырёх значащих цифр.
 */

int is_palindrome(const char *s)
{
    int i = 0;
    int j = (int)strlen(s) - 1;

    while (i < j)
    {
        if (s[i] != s[j])
            return 0;
        i++;
        j--;
    }

    return 1;
}

int main(void)
{
    char number[64];
    char fraction[8];
    char *dot;
    int count = 0;
    char *p;

    printf("Введите действительное число (до 4 цифр в дробной части): ");
    if (scanf("%63s", number) != 1)
    {
        printf("Ошибка ввода числа.\n");
        return 1;
    }

    dot = strchr(number, '.');
    if (dot == NULL)
        dot = strchr(number, ',');

    if (dot != NULL)
    {
        for (p = dot + 1; *p != '\0' && count < 4; p++)
        {
            if (isdigit((unsigned char)*p))
                fraction[count++] = *p;
        }
    }

    fraction[count] = '\0';

    if (count == 0)
    {
        printf("Дробная часть отсутствует или не содержит цифр.\n");
        return 0;
    }

    printf("Дробная часть: %s\n", fraction);

    if (is_palindrome(fraction))
        printf("Дробная часть является палиндромом.\n");
    else
        printf("Дробная часть не является палиндромом.\n");

    return 0;
}
