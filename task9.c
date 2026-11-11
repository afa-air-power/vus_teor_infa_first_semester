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

// Очистка буфера ввода (на случай некорректного ввода)
void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Вывод заголовка программы
void print_header() {
    printf("========================================\n");
    printf("     Складской учёт товаров\n");
    printf("========================================\n");
    printf("Доступно операций:\n");
    printf("  1. Добавить товар\n");
    printf("  2. Удалить товар по имени\n");
    printf("  3. Удалить товар по типу\n");
    printf("  4. Показать содержимое склада\n");
    printf("  5. Выход\n");
    printf("========================================\n");
}

// Вывод всего склада
void show_inventory() {
    printf("\n--- Содержимое склада ---\n");
    int found = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0) {
            printf("  %d) Название: %-15s | Тип: %-15s | Кол-во: %d | Цена: %.2f\n",
                   ++found, mas[i].name, mas[i].type, mas[i].counter, mas[i].price);
        }
    }
    if (found == 0) {
        printf("  Склад пуст.\n");
    }
    printf("-------------------------\n");
}

// Удаление элемента по имени
void remove_by_name(char name[NAME_LEN]) {
    int i;
    for (i = 0; i < MAX_ITEMS && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].name, name) == 0) {
            break;
        }
    }

    if (i >= MAX_ITEMS || mas[i].counter == 0) {
        printf("Товар с именем \"%s\" не найден на складе.\n", name);
        return;
    }

    mas[i].counter--;
    printf("Товар \"%s\" (тип: %s) удалён со склада. Осталось: %d шт.\n",
           mas[i].name, mas[i].type, mas[i].counter);
}

// Удаление элемента по типу
void remove_by_type(char type[NAME_LEN]) {
    int i;
    for (i = 0; i < MAX_ITEMS && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0) {
            break;
        }
    }

    if (i >= MAX_ITEMS || mas[i].counter == 0) {
        printf("Товаров с типом \"%s\" нет на складе.\n", type);
        return;
    }

    mas[i].counter--;
    printf("Товар типа \"%s\" удалён со склада. Осталось: %d шт.\n",
           type, mas[i].counter);
}

// Добавление элемента на склад
void add_element(char name[NAME_LEN], char type[NAME_LEN], double price) {
    int i;

    // Проверка: есть ли уже такой товар (по имени и типу)
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter > 0 &&
            strcmp(mas[i].name, name) == 0 &&
            strcmp(mas[i].type, type) == 0) {
            mas[i].counter++;
            printf("Товар \"%s\" (тип: %s) уже есть на складе. "
                   "Количество увеличено до %d шт.\n",
                   name, type, mas[i].counter);
            return;
        }
    }

    // Поиск свободной ячейки
    for (i = 0; i < MAX_ITEMS; i++) {
        if (mas[i].counter == 0) {
            break;
        }
    }

    if (i >= MAX_ITEMS) {
        printf("Склад заполнен! Невозможно добавить новый товар.\n");
        return;
    }

    // Заполнение ячейки
    strncpy(mas[i].name, name, NAME_LEN - 1);
    mas[i].name[NAME_LEN - 1] = '\0';
    strncpy(mas[i].type, type, NAME_LEN - 1);
    mas[i].type[NAME_LEN - 1] = '\0';
    mas[i].counter = 1;
    mas[i].price = price;

    printf("Товар \"%s\" (тип: %s, цена: %.2f) добавлен на склад.\n",
           name, type, price);
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Инициализация склада
    for (int i = 0; i < MAX_ITEMS; i++) {
        mas[i].counter = 0;
        mas[i].name[0] = '\0';
        mas[i].type[0] = '\0';
        mas[i].price = 0.0;
    }

    printf("Добро пожаловать в программу складского учёта!\n\n");

    int option;
    while (1) {
        print_header();
        printf("Выберите действие: ");

        if (scanf("%d", &option) != 1) {
            printf("\nОшибка! Введите число от 1 до 5.\n\n");
            clear_input();
            continue;
        }
        clear_input();

        switch (option) {
            case 1: {
                char name[NAME_LEN], type[NAME_LEN];
                double price;

                printf("\n--- Добавление товара ---\n");
                printf("Введите название товара: ");
                fgets(name, NAME_LEN, stdin);
                name[strcspn(name, "\n")] = '\0';

                printf("Введите тип товара: ");
                fgets(type, NAME_LEN, stdin);
                type[strcspn(type, "\n")] = '\0';

                printf("Введите цену товара: ");
                while (scanf("%lf", &price) != 1) {
                    printf("Ошибка! Введите число: ");
                    clear_input();
                }
                clear_input();

                add_element(name, type, price);
                break;
            }

            case 2: {
                char remove_name[NAME_LEN];
                printf("\n--- Удаление по имени ---\n");
                printf("Введите название товара для удаления: ");
                fgets(remove_name, NAME_LEN, stdin);
                remove_name[strcspn(remove_name, "\n")] = '\0';
                remove_by_name(remove_name);
                break;
            }

            case 3: {
                char remove_type[NAME_LEN];
                printf("\n--- Удаление по типу ---\n");
                printf("Введите тип товара для удаления: ");
                fgets(remove_type, NAME_LEN, stdin);
                remove_type[strcspn(remove_type, "\n")] = '\0';
                remove_by_type(remove_type);
                break;
            }

            case 4:
                show_inventory();
                break;

            case 5:
                printf("\nСпасибо за работу! До свидания.\n");
                return 0;

            default:
                printf("\nНеверный выбор! Введите число от 1 до 5.\n");
        }
        printf("\n");
    }

    return 0;
}
