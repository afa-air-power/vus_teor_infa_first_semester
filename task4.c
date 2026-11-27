#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NMAX 100

/*
 * Лабораторная работа №4, вариант №25.
 * 1. Сумма положительных элементов между первым нечётным
 *    и последним максимальным элементами.
 * 2. Сумма чётных элементов после последнего максимального элемента.
 * 3. Новый массив без элементов, кратных заданному числу.
 */

void input_array(int a[], int *n)
{
    int i;
    int choice;

    printf("Введите размер массива (1-%d): ", NMAX);
    if (scanf("%d", n) != 1 || *n <= 0 || *n > NMAX)
    {
        printf("Ошибка: неверный размер массива.\n");
        exit(1);
    }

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
        for (i = 0; i < *n; i++)
            a[i] = rand() % 101 - 50;
    }
    else
    {
        printf("Введите %d целых чисел:\n", *n);
        for (i = 0; i < *n; i++)
        {
            printf("  a[%d] = ", i);
            if (scanf("%d", &a[i]) != 1)
            {
                printf("Ошибка ввода элемента.\n");
                exit(1);
            }
        }
    }
}

void print_array(const int a[], int n, const char *title)
{
    int i;

    printf("\n%s\n", title);
    for (i = 0; i < n; i++)
    {
        printf("%5d", a[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    if (n % 10 != 0)
        printf("\n");
}

int first_odd(const int a[], int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (a[i] % 2 != 0)
            return i;

    return -1;
}

int last_max(const int a[], int n)
{
    int i;
    int index = 0;

    for (i = 1; i < n; i++)
        if (a[i] >= a[index])
            index = i;

    return index;
}

long long sum_between(const int a[], int left, int right)
{
    long long sum = 0;
    int i;

    for (i = left + 1; i < right; i++)
        if (a[i] > 0)
            sum += a[i];

    return sum;
}

long long sum_even_after(const int a[], int n, int index)
{
    long long sum = 0;
    int i;

    for (i = index + 1; i < n; i++)
        if (a[i] % 2 == 0)
            sum += a[i];

    return sum;
}

int remove_multiples(const int a[], int n, int b[], int divisor)
{
    int i;
    int m = 0;

    if (divisor == 0)
    {
        for (i = 0; i < n; i++)
            b[m++] = a[i];
        return m;
    }

    for (i = 0; i < n; i++)
        if (a[i] % divisor != 0)
            b[m++] = a[i];

    return m;
}

int main(void)
{
    int a[NMAX];
    int b[NMAX];
    int n;
    int m;
    int odd;
    int mx;
    int divisor;

    srand((unsigned)time(NULL));

    input_array(a, &n);
    print_array(a, n, "Исходный массив:");

    odd = first_odd(a, n);
    mx = last_max(a, n);

    printf("\nИндекс первого нечётного элемента: %d\n", odd);
    printf("Индекс последнего максимального элемента: %d (значение %d)\n",
           mx, a[mx]);

    if (odd == -1)
        printf("Первый нечётный элемент отсутствует.\n");
    else if (odd >= mx)
        printf("Положительных элементов между найденными индексами нет.\n");
    else
        printf("Сумма положительных элементов между ними: %lld\n",
               sum_between(a, odd, mx));

    printf("Сумма чётных элементов после последнего максимума: %lld\n",
           sum_even_after(a, n, mx));

    printf("\nВведите число, кратность которому нужно удалить: ");
    if (scanf("%d", &divisor) != 1)
    {
        printf("Ошибка ввода.\n");
        return 1;
    }

    m = remove_multiples(a, n, b, divisor);
    print_array(b, m, "Новый массив:");
    printf("Размер нового массива: %d\n", m);

    return 0;
}
