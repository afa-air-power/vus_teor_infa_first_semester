#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Лабораторная работа №7, вариант №25.
 * Построить новую матрицу из строк и столбцов исходной матрицы,
 * в которых находятся максимальные элементы.
 */

double **create_matrix(int n, int m)
{
    int i;
    double **a = (double **)malloc((size_t)n * sizeof(double *));

    if (a == NULL)
        return NULL;

    for (i = 0; i < n; i++)
    {
        a[i] = (double *)malloc((size_t)m * sizeof(double));
        if (a[i] == NULL)
        {
            while (i > 0)
                free(a[--i]);
            free(a);
            return NULL;
        }
    }

    return a;
}

void free_matrix(double **a, int n)
{
    int i;

    for (i = 0; i < n; i++)
        free(a[i]);
    free(a);
}

void input_matrix(double **a, int n, int m)
{
    int i, j;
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
            for (j = 0; j < m; j++)
                a[i][j] = (rand() % 201 - 100) / 10.0;
    }
    else
    {
        printf("Введите элементы матрицы %d x %d:\n", n, m);
        for (i = 0; i < n; i++)
            for (j = 0; j < m; j++)
            {
                printf("  a[%d][%d] = ", i, j);
                if (scanf("%lf", &a[i][j]) != 1)
                {
                    printf("Ошибка ввода элемента.\n");
                    exit(1);
                }
            }
    }
}

void print_matrix(double **a, int n, int m, const char *title)
{
    int i, j;

    printf("\n%s\n", title);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            printf("%8.2lf", a[i][j]);
        printf("\n");
    }
}

double find_max(double **a, int n, int m)
{
    int i, j;
    double max_value = a[0][0];

    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            if (a[i][j] > max_value)
                max_value = a[i][j];

    return max_value;
}

double **build_result(double **a, int n, int m, int *rows, int *cols)
{
    int i, j;
    double max_value = find_max(a, n, m);
    int *good_rows = (int *)calloc((size_t)n, sizeof(int));
    int *good_cols = (int *)calloc((size_t)m, sizeof(int));
    int *row_index = (int *)malloc((size_t)n * sizeof(int));
    int *col_index = (int *)malloc((size_t)m * sizeof(int));
    int rn = 0, cm = 0;
    double **result;

    if (good_rows == NULL || good_cols == NULL ||
        row_index == NULL || col_index == NULL)
    {
        free(good_rows);
        free(good_cols);
        free(row_index);
        free(col_index);
        return NULL;
    }

    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            if (a[i][j] == max_value)
            {
                good_rows[i] = 1;
                good_cols[j] = 1;
            }

    for (i = 0; i < n; i++)
        if (good_rows[i])
            row_index[rn++] = i;

    for (j = 0; j < m; j++)
        if (good_cols[j])
            col_index[cm++] = j;

    result = create_matrix(rn, cm);
    if (result != NULL)
    {
        for (i = 0; i < rn; i++)
            for (j = 0; j < cm; j++)
                result[i][j] = a[row_index[i]][col_index[j]];
    }

    free(good_rows);
    free(good_cols);
    free(row_index);
    free(col_index);

    *rows = rn;
    *cols = cm;
    return result;
}

int main(void)
{
    int n, m;
    int rows, cols;
    double **matrix;
    double **result;

    srand((unsigned)time(NULL));

    printf("Введите количество строк n: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка: неверное число строк.\n");
        return 1;
    }

    printf("Введите количество столбцов m: ");
    if (scanf("%d", &m) != 1 || m <= 0)
    {
        printf("Ошибка: неверное число столбцов.\n");
        return 1;
    }

    matrix = create_matrix(n, m);
    if (matrix == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    input_matrix(matrix, n, m);
    print_matrix(matrix, n, m, "Исходная матрица:");

    result = build_result(matrix, n, m, &rows, &cols);
    if (result == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        free_matrix(matrix, n);
        return 1;
    }

    print_matrix(result, rows, cols, "Новая матрица:");
    printf("Размер новой матрицы: %d x %d\n", rows, cols);

    free_matrix(result, rows);
    free_matrix(matrix, n);

    return 0;
}
