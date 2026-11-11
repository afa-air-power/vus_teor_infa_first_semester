//
// Created by afa on 03.09.2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_ITEMS 20
#define NAME_LEN 20

// Структура элемента склада
struct element {
    char name[NAME_LEN];
    char type[NAME_LEN];
    int counter;
    char vendor[NAME_LEN];
    double price;
};

// Глобальный массив склада
struct element mas[MAX_ITEMS];

// Очистка буфера ввода
void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Ввод строки с поддержкой пробелов
void read_line(char *buf, int size) {
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

// Подсчёт занятых ячеек
int count_items() {
    int n = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) n++;
    }
    return n;
}

// Вывод содержимого склада
void show_inventory() {
    printf("\n--- Содержимое склада ---\n");
    int found = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) {
            printf("  %d) %-15s | тип: %-15s | кол-во: %d | цена: %.2f\n",
                   ++found, mas[i].name, mas[i].type, mas[i].counter, mas[i].price);
        }
    }
    if (found == 0) printf("  Склад пуст.\n");
    printf("-------------------------\n");
}

// Удаление по имени
void remove_by_name(char name[NAME_LEN]) {
    int i;
    for (i = 0; i < MAX_ITEMS && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].name, name) == 0) break;
    }

    if (i >= MAX_ITEMS || mas[i].counter == 0) {
        printf("Товар с именем \"%s\" не найден на складе.\n", name);
        return;
    }

    mas[i].counter--;
    printf("Товар \"%s\" (тип: %s) удалён. Осталось: %d шт.\n",
           mas[i].name, mas[i].type, mas[i].counter);
}

// Удаление по типу
void remove_by_type(char type[NAME_LEN]) {
    int i;
    for (i = 0; i < MAX_ITEMS && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0) break;
    }

    if (i >= MAX_ITEMS || mas[i].counter == 0) {
        printf("Товаров с типом \"%s\" нет на складе.\n", type);
        return;
    }

    mas[i].counter--;
    printf("Товар типа \"%s\" удалён. Осталось: %d шт.\n",
           type, mas[i].counter);
}

// Добавление элемента
void add_element(char name[NAME_LEN], char type[NAME_LEN], double price) {
    int i;

    // Если такой товар (имя+тип) уже есть — увеличиваем количество
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0 &&
            strcmp(mas[i].name, name) == 0 &&
            strcmp(mas[i].type, type) == 0) {
            mas[i].counter++;
            printf("Товар \"%s\" (тип: %s) уже есть. Количество увеличено до %d шт.\n",
                   name, type, mas[i].counter);
            return;
        }
    }

    // Поиск свободной ячейки
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter == 0) break;
    }

    if (i >= MAX_ITEMS) {
        printf("Склад заполнен! Невозможно добавить новый товар.\n");
        return;
    }

    strncpy(mas[i].name, name, NAME_LEN - 1);
    mas[i].name[NAME_LEN - 1] = '\0';
    strncpy(mas[i].type, type, NAME_LEN - 1);
    mas[i].type[NAME_LEN - 1] = '\0';
    mas[i].counter = 1;
    mas[i].price = price;
    mas[i].vendor[0] = '\0';

    printf("Товар \"%s\" (тип: %s, цена: %.2f) добавлен на склад.\n",
           name, type, price);
}

// ================== СОХРАНЕНИЕ / ЗАГРУЗКА ==================

// Сохранение в бинарный файл
void save_to_file() {
    FILE *file = fopen("inventory.bin", "wb");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл для записи.\n");
        return;
    }

    int n = count_items();
    fwrite(&n, sizeof(int), 1, file);       // записываем количество
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) {
            fwrite(&mas[i], sizeof(struct element), 1, file);
        }
    }

    fclose(file);
    printf("Склад сохранён в файл inventory.bin (%d записей).\n", n);
}

// Загрузка из бинарного файла
void load_from_file() {
    FILE *file = fopen("inventory.bin", "rb");
    if (file == NULL) {
        printf("Ошибка: файл inventory.bin не найден.\n");
        return;
    }

    // Очищаем склад перед загрузкой
    for (int i = 0; i < MAX_ITEMS; i++) {
        mas[i].counter = 0;
    }

    int n = 0;
    if (fread(&n, sizeof(int), 1, file) != 1 || n < 0 || n > MAX_ITEMS) {
        printf("Ошибка: файл повреждён или имеет неверный формат.\n");
        fclose(file);
        return;
    }

    for (int i = 0; i < n; i++) {
        if (fread(&mas[i], sizeof(struct element), 1, file) != 1) {
            printf("Ошибка чтения записи #%d.\n", i + 1);
            break;
        }
    }

    fclose(file);
    printf("Склад загружен из файла inventory.bin (%d записей).\n", n);
    show_inventory();
}

// Сохранение в текстовый файл (человекочитаемый дамп)
void dump_to_file() {
    char filename[64];
    printf("Введите имя файла для дампа (например, dump.txt): ");
    read_line(filename, sizeof(filename));

    if (filename[0] == '\0') {
        strcpy(filename, "dump.txt");
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка: не удалось создать файл \"%s\".\n", filename);
        return;
    }

    fprintf(file, "=== Складской учёт: дамп ===\n");
    fprintf(file, "%-20s %-20s %-10s %-10s\n", "Название", "Тип", "Кол-во", "Цена");
    fprintf(file, "----------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) {
            fprintf(file, "%-20s %-20s %-10d %-10.2f\n",
                    mas[i].name, mas[i].type, mas[i].counter, mas[i].price);
            found++;
        }
    }

    if (found == 0) {
        fprintf(file, "(склад пуст)\n");
    }

    fprintf(file, "----------------------------------------------------------\n");
    fprintf(file, "Всего позиций: %d\n", found);

    fclose(file);
    printf("Дамп сохранён в текстовый файл \"%s\" (%d позиций).\n", filename, found);
}

// ================== МЕНЮ ==================

void print_menu() {
    printf("\n========================================\n");
    printf("     Складской учёт товаров\n");
    printf("========================================\n");
    printf("  1. Добавить товар\n");
    printf("  2. Удалить по имени\n");
    printf("  3. Удалить по типу\n");
    printf("  4. Показать содержимое\n");
    printf("  5. Сохранить в файл (inventory.bin)\n");
    printf("  6. Загрузить из файла (inventory.bin)\n");
    printf("  7. Дамп в текстовый файл\n");
    printf("  0. Выход\n");
    printf("========================================\n");
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Инициализация
    for (int i = 0; i < MAX_ITEMS; i++) {
        mas[i].counter = 0;
        mas[i].name[0] = '\0';
        mas[i].type[0] = '\0';
        mas[i].vendor[0] = '\0';
        mas[i].price = 0.0;
    }

    printf("Добро пожаловать в программу складского учёта!\n");

    int option;
    while (1) {
        print_menu();
        printf("Выберите действие: ");

        if (scanf("%d", &option) != 1) {
            printf("\nОшибка! Введите число.\n");
            clear_input();
            continue;
        }
        clear_input();

        switch (option) {
            case 1: {
                char name[NAME_LEN], type[NAME_LEN];
                double price;

                printf("\n--- Добавление товара ---\n");
                printf("Название: ");
                read_line(name, NAME_LEN);

                printf("Тип: ");
                read_line(type, NAME_LEN);

                printf("Цена: ");
                while (scanf("%lf", &price) != 1) {
                    printf("Ошибка! Введите число: ");
                    clear_input();
                }
                clear_input();

                add_element(name, type, price);
                break;
            }

            case 2: {
                char name[NAME_LEN];
                printf("\n--- Удаление по имени ---\n");
                printf("Название: ");
                read_line(name, NAME_LEN);
                remove_by_name(name);
                break;
            }

            case 3: {
                char type[NAME_LEN];
                printf("\n--- Удаление по типу ---\n");
                printf("Тип: ");
                read_line(type, NAME_LEN);
                remove_by_type(type);
                break;
            }

            case 4:
                show_inventory();
                break;

            case 5:
                save_to_file();
                break;

            case 6:
                load_from_file();
                break;

            case 7:
                dump_to_file();
                break;

            case 0:
                printf("\nСпасибо за работу! До свидания.\n");
                return 0;

            default:
                printf("\nНеверный выбор! Введите число от 0 до 7.\n");
        }
    }
    
    return 0;
}