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
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
    }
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
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0 && strcmp(mas[i].name, name) == 0) break;
    }

    if (i >= MAX_ITEMS) {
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
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0 && strcmp(mas[i].type, type) == 0) break;
    }

    if (i >= MAX_ITEMS) {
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

// ================== СОХРАНЕНИЕ / ЗАГРУЗКА (ВАЛИДНЫЙ .PBM) ==================

// Вспомогательная функция: запись буфера байт в виде строк по 8 пикселей (0 и 1)
void write_bytes_as_pbm_pixels(FILE *file, const void *data, size_t size) {
    const unsigned char *bytes = (const unsigned char *)data;
    for (size_t b = 0; b < size; b++) {
        for (int bit = 7; bit >= 0; bit--) {
            fprintf(file, "%d%c", (bytes[b] >> bit) & 1, (bit == 0) ? '\n' : ' ');
        }
    }
}

// Вспомогательная функция: чтение пикселей (0 и 1) обратно в буфер байт
int read_bytes_from_pbm_pixels(FILE *file, void *data, size_t size) {
    unsigned char *bytes = (unsigned char *)data;
    for (size_t b = 0; b < size; b++) {
        unsigned char current_byte = 0;
        for (int bit = 7; bit >= 0; bit--) {
            int pixel;
            if (fscanf(file, "%d", &pixel) != 1 || (pixel != 0 && pixel != 1)) {
                return 0; // Ошибка чтения или невалидный пиксель
            }
            current_byte |= (unsigned char)(pixel << bit);
        }
        bytes[b] = current_byte;
    }
    return 1;
}

// Сохранение в валидный чёрно-белый растровый файл inv.pbm (ASCII формат P1)
void save_to_file() {
    FILE *file = fopen("inv.pbm", "w");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл inv.pbm для записи.\n");
        return;
    }

    int n = count_items();
    size_t total_bytes = sizeof(int) + (size_t)n * sizeof(struct element);

    // Заголовок валидного PBM: P1, ширина = 8 пикселей (1 байт), высота = кол-во байт
    fprintf(file, "P1\n");
    fprintf(file, "# Warehouse database encoded as 1-bit bitmap\n");
    fprintf(file, "8 %zu\n", total_bytes);

    // Записываем количество записей и сами записи в виде пикселей
    write_bytes_as_pbm_pixels(file, &n, sizeof(int));
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) {
            write_bytes_as_pbm_pixels(file, &mas[i], sizeof(struct element));
        }
    }

    fclose(file);
    printf("Склад сохранён в валидный файл inv.pbm (%d записей, картинка 8x%zu px).\n",
           n, total_bytes);
}

// Загрузка из валидного файла inv.pbm
void load_from_file() {
    FILE *file = fopen("inv.pbm", "r");
    if (file == NULL) {
        printf("Ошибка: файл inv.pbm не найден.\n");
        return;
    }

    char magic[4];
    if (fscanf(file, "%2s", magic) != 1 || strcmp(magic, "P1") != 0) {
        printf("Ошибка: файл inv.pbm не является валидным PBM (ожидался заголовок P1).\n");
        fclose(file);
        return;
    }

    // Пропускаем возможные комментарии (# ...) перед размерами изображения
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') continue;
        if (ch == '#') {
            while ((ch = fgetc(file)) != '\n' && ch != EOF);
        } else {
            ungetc(ch, file);
            break;
        }
    }

    int width = 0;
    size_t height = 0;
    if (fscanf(file, "%d %zu", &width, &height) != 2 || width != 8 || height < sizeof(int)) {
        printf("Ошибка: некорректные размеры изображения в inv.pbm.\n");
        fclose(file);
        return;
    }

    // Очищаем склад перед загрузкой
    for (int i = 0; i < MAX_ITEMS; i++) {
        mas[i].counter = 0;
    }

    int n = 0;
    if (!read_bytes_from_pbm_pixels(file, &n, sizeof(int)) || n < 0 || n > MAX_ITEMS) {
        printf("Ошибка: повреждены данные о количестве записей в inv.pbm.\n");
        fclose(file);
        return;
    }

    size_t expected_height = sizeof(int) + (size_t)n * sizeof(struct element);
    if (height != expected_height) {
        printf("Ошибка: высота изображения (%zu) не совпадает с размером данных (%zu).\n",
               height, expected_height);
        fclose(file);
        return;
    }

    for (int i = 0; i < n; i++) {
        if (!read_bytes_from_pbm_pixels(file, &mas[i], sizeof(struct element))) {
            printf("Ошибка чтения пикселей для записи #%d.\n", i + 1);
            mas[i].counter = 0;
            break;
        }
    }

    fclose(file);
    printf("Склад успешно декодирован из inv.pbm (%d записей).\n", n);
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
    printf("  5. Сохранить в файл (inv.pbm)\n");
    printf("  6. Загрузить из файла (inv.pbm)\n");
    printf("  7. Сохранить текстовый дамп\n");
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