//
// Created by afa on 03.09.2026.
//
//
// Поиск строк и столбцов, содержащих максимальный элемент
//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_N 50
#define MAX_M 50

int matrix[MAX_N][MAX_M];
int result[MAX_N][MAX_M];

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_line(int m, const char *left, const char *mid, const char *right) {
    printf("%s", left);
    for (int j = 0; j < m; j++) {
        printf("------");
        if (j < m - 1) printf("%s", mid);
    }
    printf("%s\n", right);
}

void print_matrix(int mat[MAX_N][MAX_M], int n, int m, const char *title) {
    printf("\n%s\n", title);
    print_line(m, "+", "+", "+");
    for (int i = 0; i < n; i++) {
        printf("|");
        for (int j = 0; j < m; j++) {
            printf("%5d |", mat[i][j]);
        }
        printf("\n");
        print_line(m, "+", "+", "+");
    }
}

void input_matrix_manual(int mat[MAX_N][MAX_M], int n, int m) {
    printf("\nВведите элементы матрицы (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("  [%d][%d] = ", i, j);
            while (scanf("%d", &mat[i][j]) != 1) {
                printf("  Ошибка! Введите целое число: ");
                clear_input();
            }
        }
    }
}

void input_matrix_random(int mat[MAX_N][MAX_M], int n, int m) {
    int lo, hi;
    printf("\nВведите диапазон случайных чисел (например, -20 50): ");
    while (scanf("%d %d", &lo, &hi) != 2 || lo > hi) {
        printf("Ошибка! Введите два числа, где первое <= второе: ");
        clear_input();
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            mat[i][j] = lo + rand() % (hi - lo + 1);
        }
    }
    printf("Матрица успешно сгенерирована.\n");
}

int find_max(int mat[MAX_N][MAX_M], int n, int m) {
    int mx = mat[0][0];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] > mx) mx = mat[i][j];
        }
    }
    return mx;
}

void process_mode1(int src[MAX_N][MAX_M], int dst[MAX_N][MAX_M], int n, int m) {
    int mx = find_max(src, n, m);

    int good_row[MAX_N] = {0};
    int good_col[MAX_M] = {0};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (src[i][j] == mx) {
                good_row[i] = 1;
                good_col[j] = 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            dst[i][j] = (good_row[i] && good_col[j]) ? src[i][j] : 0;
        }
    }
}

// Режим 2: оставить только ячейки, равные максимуму
//          (все остальные — занулить)
void process_mode2(int src[MAX_N][MAX_M], int dst[MAX_N][MAX_M], int n, int m) {
    int mx = find_max(src, n, m);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            dst[i][j] = (src[i][j] == mx) ? src[i][j] : 0;
        }
    }
}

int main() {
    srand(time(NULL));

    printf("========================================\n");
    printf("  Обработка матрицы по максимуму\n");
    printf("========================================\n\n");
    printf("Программа находит максимальный элемент матрицы\n");
    printf("и формирует новую матрицу по одному из режимов:\n\n");
    printf("  Режим 1: оставить только ячейки, чья строка И\n");
    printf("           столбец содержат максимум (пересечение)\n");
    printf("  Режим 2: оставить только сами максимумы\n");
    printf("           (все остальные обнуляются)\n\n");

    int n, m;
    printf("Введите количество строк (1-%d): ", MAX_N);
    while (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        printf("Ошибка! Введите число от 1 до %d: ", MAX_N);
        clear_input();
    }

    printf("Введите количество столбцов (1-%d): ", MAX_M);
    while (scanf("%d", &m) != 1 || m < 1 || m > MAX_M) {
        printf("Ошибка! Введите число от 1 до %d: ", MAX_M);
        clear_input();
    }

    int choice;
    printf("\nВыберите способ заполнения матрицы:\n");
    printf("  1 - Ввести вручную\n");
    printf("  2 - Сгенерировать случайно\n");
    printf("Ваш выбор: ");
    while (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка! Введите 1 или 2: ");
        clear_input();
    }

    if (choice == 1) {
        input_matrix_manual(matrix, n, m);
    } else {
        input_matrix_random(matrix, n, m);
    }

    print_matrix(matrix, n, m, "--- Исходная матрица ---");

    int mx = find_max(matrix, n, m);
    printf("\nМаксимальный элемент: %d\n", mx);
    int mode;
    printf("\nВыберите режим обработки:\n");
    printf("  1 - Пересечение «хороших» строк и столбцов\n");
    printf("  2 - Только ячейки с максимумом\n");
    printf("Ваш выбор: ");
    while (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Ошибка! Введите 1 или 2: ");
        clear_input();
    }

    if (mode == 1) {
        process_mode1(matrix, result, n, m);
        print_matrix(result, n, m, "--- Результат (режим 1) ---");
    } else {
        process_mode2(matrix, result, n, m);
        print_matrix(result, n, m, "--- Результат (режим 2) ---");
    }

    printf("\nГотово! Обработка завершена.\n");
    return 0;
}