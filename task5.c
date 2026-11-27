#include <stdio.h>
#include <stdlib.h>

/*
 * Лабораторная работа №5, вариант №25.
 * Для каждого из n чисел прибавить заданную цифру
 * к первой (старшей) цифре числа.
 */

int add_to_first_digit(int x, int digit)
{
    int sign = 1;
    int weight = 1;
    int y;
    int first;
    int rest;

    if (x < 0)
    {
        sign = -1;
        x = -x;
    }

    y = x;
    while (y >= 10)
    {
        y /= 10;
        weight *= 10;
    }

    first = y;
    rest = x % weight;

    return sign * ((first + digit) * weight + rest);
}

int main(void)
{
    int n;
    int digit;
    int i;

    printf("Введите количество чисел n: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка: n должно быть положительным.\n");
        return 1;
    }

    printf("Введите цифру, которую нужно прибавить к первой цифре: ");
    if (scanf("%d", &digit) != 1 || digit < 0 || digit > 9)
    {
        printf("Ошибка: нужна цифра от 0 до 9.\n");
        return 1;
    }

    printf("\n+------+------------+------------+\n");
    printf("|  №   | Исходное   | Результат  |\n");
    printf("+------+------------+------------+\n");

    for (i = 0; i < n; i++)
    {
        int x;
        int result;

        printf("Введите число №%d: ", i + 1);
        if (scanf("%d", &x) != 1)
        {
            printf("Ошибка ввода числа.\n");
            return 1;
        }

        result = add_to_first_digit(x, digit);
        printf("| %4d | %10d | %10d |\n", i + 1, x, result);
    }

    printf("+------+------------+------------+\n");
    return 0;
}
