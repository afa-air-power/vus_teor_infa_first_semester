#include <stdio.h>
#include <math.h>

/*
 * Лабораторная работа №3, вариант №25.
 * Ряд: x^2/4! - x^4/6! + x^6/8! - x^8/10! + ...
 * Контрольная формула: (cos x - 1) / x^2 + 1/2.
 */

static double my_abs(double x)
{
    return x < 0.0 ? -x : x;
}

void series_sum(double x, double eps,
                double *sum, double *last_term, int *count)
{
    double term = x * x / 24.0;   /* x^2 / 4! */
    double s = 0.0;
    int k = 0;

    *last_term = 0.0;

    while (my_abs(term) >= eps)
    {
        s += term;
        k++;
        *last_term = term;

        /* t(k+1) = -t(k) * x^2 / ((2k+3)(2k+4)) */
        term = -term * x * x / ((2.0 * k + 3.0) * (2.0 * k + 4.0));
    }

    *sum = s;
    *count = k;
}

double control_value(double x)
{
    if (my_abs(x) < 1e-12)
        return 0.0;

    return (cos(x) - 1.0) / (x * x) + 0.5;
}

int main(void)
{
    double x, eps;
    double sum, last_term;
    double control;
    int count;
    int i;

    printf("Введите значение x: ");
    if (scanf("%lf", &x) != 1)
    {
        printf("Ошибка: неверно введено x.\n");
        return 1;
    }

    printf("Введите точность e (e > 0): ");
    if (scanf("%lf", &eps) != 1 || eps <= 0.0)
    {
        printf("Ошибка: точность должна быть положительной.\n");
        return 1;
    }

    control = control_value(x);

    printf("\nКонтрольное значение: %.12lf\n\n", control);
    printf("+------------+----------------+----------------+----------+\n");
    printf("| Точность   |  Сумма ряда    | Последнее сла- |  Число   |\n");
    printf("|            |                | гаемое         | слагаемых|\n");
    printf("+------------+----------------+----------------+----------+\n");

    for (i = 0; i < 3; i++)
    {
        double current_eps = eps;

        if (i == 1)
            current_eps = eps / 10.0;
        if (i == 2)
            current_eps = eps / 100.0;

        series_sum(x, current_eps, &sum, &last_term, &count);
        printf("| %10.2e | %14.10lf | %14.10e | %8d |\n",
               current_eps, sum, last_term, count);
    }

    printf("+------------+----------------+----------------+----------+\n");
    return 0;
}
