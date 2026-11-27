#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define STR_LEN 40

/*
 * Лабораторная работа №9, вариант №25.
 * Список товаров на радиорынке: наименование, тип,
 * фирма-производитель, количество, цена.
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

void read_item(struct item *p)
{
    read_line(p->name, STR_LEN);
    read_line(p->type, STR_LEN);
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

void print_items(const struct item *a, int n, const char *title)
{
    int i;

    printf("\n%s\n", title);
    printf("+----+----------------------+----------------------+----------------------+----------+----------+\n");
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

int remove_by_name(struct item *a, int n, const char *name)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (strcmp(a[i].name, name) == 0)
        {
            int j;

            for (j = i; j < n - 1; j++)
                a[j] = a[j + 1];

            n--;
            i--;
        }
    }

    return n;
}

int find_min_quantity(const struct item *a, int n)
{
    int i;
    int index = 0;

    for (i = 1; i < n; i++)
        if (a[i].quantity < a[index].quantity)
            index = i;

    return index;
}

int insert_after(struct item *a, int n, int position, const struct item *new_item)
{
    int i;

    if (n >= MAX_ITEMS)
    {
        printf("Ошибка: массив заполнен.\n");
        return n;
    }

    for (i = n; i > position + 1; i--)
        a[i] = a[i - 1];

    a[position + 1] = *new_item;
    return n + 1;
}

int main(void)
{
    struct item items[MAX_ITEMS];
    struct item new_item;
    char delete_name[STR_LEN];
    int n;
    int i;
    int min_index;

    printf("Введите количество товаров (1-%d): ", MAX_ITEMS);
    n = read_int("");
    if (n <= 0 || n > MAX_ITEMS)
    {
        printf("Ошибка: неверное количество товаров.\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nТовар №%d\n", i + 1);
        printf("Наименование: ");
        read_line(items[i].name, STR_LEN);
        printf("Тип: ");
        read_line(items[i].type, STR_LEN);
        printf("Фирма-производитель: ");
        read_line(items[i].vendor, STR_LEN);
        items[i].quantity = read_int("Количество: ");
        items[i].price = read_double("Цена: ");
    }

    print_items(items, n, "Исходный список товаров:");

    printf("\nВведите наименование товаров для удаления: ");
    read_line(delete_name, STR_LEN);
    {
        int old_count = n;
        n = remove_by_name(items, n, delete_name);
        printf("Удалено товаров: %d\n", old_count - n);
    }

    print_items(items, n, "Список после удаления:");

    if (n == 0)
    {
        printf("\nСписок пуст, добавлять товар не после чего.\n");
        return 0;
    }

    min_index = find_min_quantity(items, n);
    printf("\nТовар с минимальным количеством: %s (%d шт.), позиция %d\n",
           items[min_index].name, items[min_index].quantity, min_index + 1);

    printf("\nВведите данные нового товара:\n");
    printf("Наименование: ");
    read_line(new_item.name, STR_LEN);
    printf("Тип: ");
    read_line(new_item.type, STR_LEN);
    printf("Фирма-производитель: ");
    read_line(new_item.vendor, STR_LEN);
    new_item.quantity = read_int("Количество: ");
    new_item.price = read_double("Цена: ");

    n = insert_after(items, n, min_index, &new_item);

    print_items(items, n, "Итоговый список товаров:");

    return 0;
}
