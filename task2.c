#include <stdio.h>
#include <math.h>

/*
 * Лабораторная работа №2, вариант №25.
 * Табулирование периодической функции, заданной графиком.
 * Период функции равен 6.
 */

double func(double x)
{
    double r = fmod(x, 6.0);

    if (r < 0.0)
        r += 6.0;

    if (r < 2.0)
        return sqrt(1.0 - (r - 1.0) * (r - 1.0));
    if (r < 3.0)
        return sqrt(1.0 - (r - 3.0) * (r - 3.0));
    if (r < 4.0)
        return 4.0 - r;

    return sqrt(1.0 - (r - 5.0) * (r - 5.0));
}

int main(void)
{
    double a, b, n;
    double min_value, max_value;
    int i;

    printf("Введите начало отрезка a: ");
    if (scanf("%lf", &a) != 1)
    {
        printf("Ошибка: неверно введено a.\n");
        return 1;
    }

    printf("Введите конец отрезка b: ");
    if (scanf("%lf", &b) != 1)
    {
        printf("Ошибка: неверно введено b.\n");
        return 1;
    }

    printf("Введите число точек табулирования n (n > 100): ");
    if (scanf("%lf", &n) != 1 || n <= 100.0)
    {
        printf("Ошибка: число точек должно быть больше 100.\n");
        return 1;
    }

    if (a > b)
    {
        double t = a;
        a = b;
        b = t;
    }

    min_value = func(a);
    max_value = func(a);

    for (i = 1; i < (int)n; i++)
    {
        double x = a + (b - a) * i / n;
        double y = func(x);

        if (y < min_value)
            min_value = y;
        if (y > max_value)
            max_value = y;
    }

    printf("\n");
    printf("Таблица значений функции на полуинтервале [%.3lf; %.3lf)\n", a, b);
    printf("Минимум: %.6lf, максимум: %.6lf\n\n", min_value, max_value);

    for (i = 0; i < (int)n; i++)
    {
        double x = a + (b - a) * i / n;
        double y = func(x);

        if (i % 30 == 0)
        {
            printf("Страница %d\n", i / 30 + 1);
            printf("+------+------------+------------+------------+\n");
            printf("|  №   |     x      |    f(x)    |  min/max   |\n");
            printf("+------+------------+------------+------------+\n");
        }

        printf("| %4d | %10.5lf | %10.5lf | ", i + 1, x, y);

        if (fabs(y - min_value) < 1e-9)
            printf("%10.5lf |\n", min_value);
        else if (fabs(y - max_value) < 1e-9)
            printf("%10.5lf |\n", max_value);
        else
            printf("           |\n");

        if (i % 30 == 29 || i == (int)n - 1)
        {
            printf("+------+------------+------------+------------+\n\n");
        }
    }

    return 0;
}
