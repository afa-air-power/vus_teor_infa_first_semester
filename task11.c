#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define STR_LEN 40

/*
 * Лабораторная работа №11, вариант №25.
 * Бинарный файл для массива структур товаров (вариант №25 работы 9).
 * Удалить все товары заданного наименования и добавить товар
 * после товара с минимальным количеством.
 */

struct item
{
    char name[STR_LEN];
    char type[STR_LEN];
    char vendor[STR_LEN];
    int quantity;
    double price;
};

void read_line(char *s, int size)
{
    if (fgets(s, size, stdin) != NULL)
        s[strcspn(s, "\n")] = '\0';
}

int read_int(const char *prompt)
{
    char line[32];
    int value;

    printf("%s", prompt);
    read_line(line, sizeof(line));
    if (sscanf(line, "%d", &value) != 1)
    {
        printf("Ошибка: введено не целое число.\n");
        exit(1);
    }

    return value;
}

double read_double(const char *prompt)
{
    char line[32];
    double value;

    printf("%s", prompt);
    read_line(line, sizeof(line));
    if (sscanf(line, "%lf", &value) != 1)
    {
        printf("Ошибка: введено не число.\n");
        exit(1);
    }

    return value;
}

void input_item(struct item *p)
{
    printf("Наименование: ");
    read_line(p->name, STR_LEN);
    printf("Тип: ");
    read_line(p->type, STR_LEN);
    printf("Фирма-производитель: ");
    read_line(p->vendor, STR_LEN);
    p->quantity = read_int("Количество: ");
    p->price = read_double("Цена: ");
}

int utf8_length(const char *s)
{
    int len = 0;

    while (*s != '\0')
    {
        if (((unsigned char)*s & 0xC0) != 0x80)
            len++;
        s++;
    }

    return len;
}

void print_padded(const char *s, int width)
{
    int len = utf8_length(s);

    printf("%s", s);
    while (len < width)
    {
        printf(" ");
        len++;
    }
}

void print_items(const struct item *a, int n)
{
    int i;

    printf("\n+----+----------------------+----------------------+----------------------+----------+----------+\n");
    printf("| №  | Наименование         | Тип                  | Фирма                | Кол-во   | Цена     |\n");
    printf("+----+----------------------+----------------------+----------------------+----------+----------+\n");

    for (i = 0; i < n; i++)
    {
        printf("| %2d | ", i + 1);
        print_padded(a[i].name, 20);
        printf(" | ");
        print_padded(a[i].type, 20);
        printf(" | ");
        print_padded(a[i].vendor, 20);
        printf(" | %8d | %8.2lf |\n", a[i].quantity, a[i].price);
    }

    printf("+----+----------------------+----------------------+----------------------+----------+----------+\n");
}

int read_all(FILE *f, struct item *a, int max_items)
{
    int n = 0;

    while (n < max_items && fread(&a[n], sizeof(struct item), 1, f) == 1)
        n++;

    return n;
}

int write_all(FILE *f, const struct item *a, int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (fwrite(&a[i], sizeof(struct item), 1, f) != 1)
            return 0;

    return 1;
}

int create_file(const char *filename)
{
    FILE *f;
    struct item a[MAX_ITEMS];
    int n;
    int i;

    n = read_int("Введите количество товаров: ");
    if (n <= 0 || n > MAX_ITEMS)
    {
        printf("Ошибка: неверное количество товаров.\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nТовар №%d\n", i + 1);
        input_item(&a[i]);
    }

    f = fopen(filename, "wb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s для записи.\n", filename);
        return 0;
    }

    if (!write_all(f, a, n))
    {
        printf("Ошибка записи в файл.\n");
        fclose(f);
        return 0;
    }

    fclose(f);
    printf("Файл %s создан, записей: %d\n", filename, n);
    return 1;
}

void print_file(const char *filename)
{
    FILE *f;
    struct item a[MAX_ITEMS];
    int n;

    f = fopen(filename, "rb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s.\n", filename);
        return;
    }

    n = read_all(f, a, MAX_ITEMS);
    fclose(f);

    print_items(a, n);
    printf("Всего записей: %d\n", n);
}

int delete_by_name(const char *filename, const char *name)
{
    FILE *f;
    struct item a[MAX_ITEMS];
    struct item result[MAX_ITEMS];
    int n;
    int m = 0;
    int i;
    int removed = 0;

    f = fopen(filename, "rb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s.\n", filename);
        return 0;
    }

    n = read_all(f, a, MAX_ITEMS);
    fclose(f);

    for (i = 0; i < n; i++)
    {
        if (strcmp(a[i].name, name) == 0)
            removed++;
        else
            result[m++] = a[i];
    }

    f = fopen(filename, "wb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл для записи.\n");
        return 0;
    }

    write_all(f, result, m);
    fclose(f);

    printf("Удалено записей: %d, осталось: %d\n", removed, m);
    return 1;
}

int add_after_min(const char *filename)
{
    FILE *f;
    struct item a[MAX_ITEMS];
    struct item new_item;
    int n;
    int i;
    int min_index = 0;

    f = fopen(filename, "rb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s.\n", filename);
        return 0;
    }

    n = read_all(f, a, MAX_ITEMS);
    fclose(f);

    if (n == 0)
    {
        printf("Файл пуст, добавлять товар не после чего.\n");
        return 0;
    }

    if (n >= MAX_ITEMS)
    {
        printf("Ошибка: файл заполнен.\n");
        return 0;
    }

    for (i = 1; i < n; i++)
        if (a[i].quantity < a[min_index].quantity)
            min_index = i;

    printf("Товар с минимальным количеством: %s (%d шт.), позиция %d\n",
           a[min_index].name, a[min_index].quantity, min_index + 1);

    printf("\nВведите данные нового товара:\n");
    input_item(&new_item);

    for (i = n; i > min_index + 1; i--)
        a[i] = a[i - 1];
    a[min_index + 1] = new_item;

    f = fopen(filename, "wb");
    if (f == NULL)
    {
        printf("Ошибка: не удалось открыть файл для записи.\n");
        return 0;
    }

    write_all(f, a, n + 1);
    fclose(f);

    printf("Товар добавлен, записей стало: %d\n", n + 1);
    return 1;
}

void print_menu(void)
{
    printf("\n========================================\n");
    printf("     Работа с бинарным файлом товаров\n");
    printf("========================================\n");
    printf("  1. Создать файл\n");
    printf("  2. Просмотреть файл\n");
    printf("  3. Удалить товары по наименованию\n");
    printf("  4. Добавить товар после товара с минимальным количеством\n");
    printf("  5. Задать имя файла\n");
    printf("  0. Выход\n");
    printf("========================================\n");
}

int main(void)
{
    char filename[64] = "inv.bin";
    int choice;

    printf("Программа работы с бинарным файлом товаров.\n");

    while (1)
    {
        print_menu();
        printf("Текущий файл: %s\n", filename);
        choice = read_int("Выберите действие: ");

        switch (choice)
        {
            case 1:
                create_file(filename);
                break;

            case 2:
                print_file(filename);
                break;

            case 3:
            {
                char name[STR_LEN];

                printf("Введите наименование для удаления: ");
                read_line(name, STR_LEN);
                delete_by_name(filename, name);
                break;
            }

            case 4:
                add_after_min(filename);
                break;

            case 5:
                printf("Введите имя файла: ");
                read_line(filename, sizeof(filename));
                break;

            case 0:
                printf("Работа завершена.\n");
                return 0;

            default:
                printf("Ошибка: неверный пункт меню.\n");
        }
    }
}
