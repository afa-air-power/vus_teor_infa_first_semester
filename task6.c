#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void printArray(int mas[], int len, const char *title) {
    printf("%s\n", title);
    printf("[ ");
    for (int i = 0; i < len; i++) {
        printf("%d ", mas[i]);
    }
    printf("]\n");
}

void inputArrayManual(int mas[], int len) {
    printf("\nВведите %d целых чисел (каждое с новой строки или через пробел):\n", len);
    for (int i = 0; i < len; i++) {
        printf("  mas[%d] = ", i);
        while (scanf("%d", &mas[i]) != 1) {
            printf("  Ошибка! Введите целое число: ");
            while (getchar() != '\n');
        }
    }
}

void inputArrayRandom(int mas[], int len) {
    for (int i = 0; i < len; i++) {
        mas[i] = rand() % 100;
        if (rand() % 2 == 0) mas[i] = -mas[i];
        if (rand() % 13 == 0) mas[i] = 0;
    }
}
void sort(int mas[], int len) {
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (mas[j] * mas[j + 1] > 0) {
                if (abs(mas[j]) > abs(mas[j + 1]) && mas[j] * mas[j + 1])
                    swap(&mas[j], &mas[j + 1]);
            }
        }
    }

}
int main() {
    int len;
    srand(time(NULL));
    printf("========================================\n");
    printf("  Программа сортировки массива\n");
    printf("  (сортировка по модулю внутри групп\n");
    printf("   положительных и отрицательных чисел)\n");
    printf("========================================\n\n");
    printf("Введите количество элементов массива: ");
    if (scanf("%d", &len) != 1 || len <= 0) {
        printf("Ошибка: введено некорректное число!\n");
        return 1;
    }
    int mas[len];
    int choice;
    printf("\nВыберите способ заполнения массива:\n");
    printf("  1 - Ввести вручную\n");
    printf("  2 - Сгенерировать случайно\n");
    printf("Ваш выбор: ");
    while (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка! Введите 1 или 2: ");
        while (getchar() != '\n');
    }
    if (choice == 1) {
        inputArrayManual(mas, len);
    } else {
        inputArrayRandom(mas, len);
        printf("\nМассив успешно сгенерирован случайным образом.\n");
    }
    printf("\n--- Исходный массив ---\n");
    printArray(mas, len, "Ваш массив:");
    sort(mas,len);

    printf("\n--- Результат сортировки ---\n");
    printArray(mas, len, "Отсортированный массив:");
    printf("\nГотово! Сортировка выполнена успешно.\n");
    return 0;
}
