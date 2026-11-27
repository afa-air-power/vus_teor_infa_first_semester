#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Лабораторная работа №6, вариант №25.
 * Положительные элементы - по возрастанию,
 * отрицательные - по убыванию,
 * нулевые элементы остаются на своих местах.
 */

void swap(double *a, double *b)
{
    double t = *a;
    *a = *b;
    *b = t;
}

double *create_array(int n)
{
    double *a = (double *)malloc((size_t)n * sizeof(double));

    if (a == NULL)
    {
        printf("Ошибка: не удалось выделить память.\n");
        exit(1);
    }

    return a;
}

void input_array(double *a, int n)
{
    int i;
    int choice;

    printf("Выберите способ заполнения:\n");
    printf("  1 - случайными числами\n");
    printf("  2 - вручную\n");
    printf("Ваш выбор: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
    {
        printf("Ошибка: неверный выбор.\n");
        exit(1);
    }

    if (choice == 1)
    {
        for (i = 0; i < n; i++)
        {
            a[i] = (rand() % 101 - 50) / 2.0;
            if (rand() % 10 == 0)
                a[i] = 0.0;
        }
    }
    else
    {
        printf("Введите %d вещественных чисел:\n", n);
        for (i = 0; i < n; i++)
        {
            printf("  a[%d] = ", i);
            if (scanf("%lf", &a[i]) != 1)
            {
                printf("Ошибка ввода элемента.\n");
                exit(1);
            }
        }
    }
}

void print_array(const double *a, int n, const char *title)
{
    int i;

    printf("\n%s\n", title);
    for (i = 0; i < n; i++)
        printf("%8.2lf", a[i]);
    printf("\n");
}

int is_out_of_order(double left, double right)
{
    if (left > 0.0 && right > 0.0)
        return left > right;       /* положительные по возрастанию */

    if (left < 0.0 && right < 0.0)
        return left < right;       /* отрицательные по убыванию */

    return 0;                      /* разные знаки не переставляем */
}

void sort_array(double *a, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        if (a[i] == 0.0)
            continue;

        for (j = i + 1; j < n; j++)
        {
            if (a[j] == 0.0)
                continue;

            if (is_out_of_order(a[i], a[j]))
                swap(&a[i], &a[j]);
        }
    }
}

int main(void)
{
    int n;
    double *a;

    srand((unsigned)time(NULL));

    printf("Введите количество элементов массива: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка: неверный размер массива.\n");
        return 1;
    }

    a = create_array(n);
    input_array(a, n);
    print_array(a, n, "Исходный массив:");

    sort_array(a, n);
    print_array(a, n, "Отсортированный массив:");

    free(a);
    return 0;
}
