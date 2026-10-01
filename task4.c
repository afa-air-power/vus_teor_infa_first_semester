#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int len;
    printf("╔══════════════════════════════════════════════╗\n");
    printf("║     ОБРАБОТКА МАССИВА ЧИСЕЛ                  ║\n");
    printf("╚══════════════════════════════════════════════╝\n\n");

    printf("Введите размер массива: ");
    scanf("%d", &len);

    if (len <= 0) {
        printf("Ошибка: размер массива должен быть положительным!\n");
        return 1;
    }

    int mas[len];
    while (1) {
        printf("\nВыберите способ заполнения массива:\n");
        printf("  1 - Случайными числами\n");
        printf("  2 - Ввести вручную с клавиатуры\n");
        printf("Ваш выбор: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\n>>> Заполнение массива случайными числами...\n");
            for (int i = 0; i < len; i++) {
                mas[i] = rand() % 200 - 100;
            }
            break;
        }
        if (choice == 2) {
            printf("\n>>> Введите %d элементов массива:\n", len);
            for (int i = 0; i < len; i++) {
                printf("  Элемент [%d]: ", i);
                scanf("%d", &mas[i]);
            }
            break;

        }

        printf("Ошибка: неверный выбор!\n");


    }

    printf("\n┌──────────── ИСХОДНЫЙ МАССИВ ────────────┐\n");
    for (int i = 0; i < len; i++) {
        printf("%6d ", mas[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
    if (len % 10 != 0) printf("\n");
    printf("└─────────────────────────────────────────┘\n");
    int key = 2;
    int i = 0;
    while (i < len && mas[i] % 2 == 0) i++;
    printf("\n[1] Индекс первого нечётного элемента: %d\n", i);
    int j = len - 1;
    for (int h = len - 1; h >= 0; h--) {
        if (mas[h] > mas[j]) j = h;
    }
    printf("[2] Индекс последнего максимального элемента: %d (значение: %d)\n", j, mas[j]);

    long long sum1 = 0;
    for (int k = i; k < j; k++) {
        if (mas[k] > 0) sum1 += mas[k];
    }
    printf("[3] Сумма положительных элементов между индексами %d и %d: %lld\n", i, j, sum1);
    long long sum2 = 0;
    for (int k = j; k < len; k++) {
        if (mas[k] % 2 == 0) sum2 += mas[k];
    }
    printf("[4] Сумма чётных элементов от индекса (последнего максимального) %d до конца: %lld\n", j, sum2);
    int nwe[len];
    int new_size = 0;
    for (int k = 0; k < len; k++) {
        if (mas[k] % key != 0) {
            nwe[new_size] = mas[k];
            new_size++;
        }
    }
    printf("\n┌──── МАССИВ БЕЗ ЧИСЕЛ, КРАТНЫХ %d ────┐\n", key);
    if (new_size == 0) {
        printf("  (пусто)\n");
    } else {
        for (int k = 0; k < new_size; k++) {
            printf("%6d ", nwe[k]);
            if ((k + 1) % 10 == 0) printf("\n");
        }
        if (new_size % 10 != 0) printf("\n");
    }
    printf("└─────────────────────────────────────┘\n");
    printf("\n>>> Обработка завершена успешно!\n");
    return 0;
}