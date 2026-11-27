#include <stdio.h>
#include <math.h>

#define MAX_DIGITS 4
#define EPS 1e-9

/*
 * Лабораторная работа №1, вариант №25.
 * Определить, является ли палиндромом дробная часть
 * действительного числа, имеющего до четырёх значащих цифр.
 */

int extract_fraction_digits(double x, int digits[MAX_DIGITS])
{
    double f = fabs(x) - floor(fabs(x));
    int count = 0;

    while (f > EPS && count < MAX_DIGITS)
    {
        f *= 10.0;
        digits[count] = (int)(f + EPS);
        f -= digits[count];

        if (f < EPS)
            f = 0.0;

        count++;
    }

    return count;
}

int is_palindrome(const int digits[], int count)
{
    int i;

    for (i = 0; i < count / 2; i++)
        if (digits[i] != digits[count - 1 - i])
            return 0;

    return 1;
}

void print_digits(const int digits[], int count)
{
    int i;

    for (i = 0; i < count; i++)
        printf("%d", digits[i]);
}

int main(void)
{
    double x;
    int digits[MAX_DIGITS];
    int count;

    printf("Введите действительное число (до 4 цифр в дробной части): ");
    if (scanf("%lf", &x) != 1)
    {
        printf("Ошибка ввода числа.\n");
        return 1;
    }

    count = extract_fraction_digits(x, digits);

    if (count == 0)
    {
        printf("Дробная часть отсутствует.\n");
        return 0;
    }

    printf("Дробная часть: 0.");
    print_digits(digits, count);
    printf("\n");

    if (is_palindrome(digits, count))
        printf("Дробная часть является палиндромом.\n");
    else
        printf("Дробная часть не является палиндромом.\n");

    return 0;
}
