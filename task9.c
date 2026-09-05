#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for an element in the inventory
struct element {
    char name[20];
    char type[20];
    int counter;
    char vendor[20];
    double price;
};

// Global array to store elements in the inventory
struct element mas[20];

// Function to remove an element by its name
void remove_by_name(char name[20]) {
    int i;
    for (i = 0; i < 20 && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].name, name) == 0) {
            break;
        }
    }

    if (i >= 20 || mas[i].counter == 0) {
        printf("Element not found in inventory.\n");
        return;
    }

    // Decrement the counter of the removed element
    mas[i].counter--;

    printf("Element %s with type %s has been removed from the inventory.\n", mas[i].name,
mas[i].type);
}

// Function to remove an element by its type
void remove_by_type(char type[20]) {
    int i;
    for (i = 0; i < 20 && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0) {
            break;
        }
    }

    if (i >= 20 || mas[i].counter == 0) {
        printf("No elements with type %s in the inventory.\n", type);
        return;
    }

    // Decrement the counter of the removed element
    mas[i].counter--;

    printf("Element with type %s has been removed from the inventory.\n", type);
}

// Function to add an element to the inventory
void add_element(char name[20], char type[20], double price) {
    int i;
    for (i = 0; i < 20 && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0) {
            break;
        }
    }

    if (i >= 20 || mas[i].counter <= mas[i].price) {
        printf("Inventory is full. Cannot add new element.\n");
        return;
    }

    // Create a new element and copy its values to the array
    struct element new_element = {name, type, price};

    int min_counter = 20; // Initialize minimum counter to 20
    for (i = 0; i < 20 && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0 && mas[i].price <= new_element.price) {
            if (mas[i].counter < min_counter) {
                min_counter = mas[i].counter;
            }
        }
    }

    // Update the element with the lowest counter and price
    for (i = 0; i < 20 && mas[i].counter > 0; i++) {
        if (strcmp(mas[i].type, type) == 0 && mas[i].price <= new_element.price &&
mas[i].counter == min_counter) {
            break;
        }
    }

    // Update the counter of the updated element
    mas[i].counter++;
    printf("Element %s with type %s has been added to the inventory.\n", new_element.name,
new_element.type);

    // Add the new element's values to the array
    strcpy(mas[i].name, new_element.name);
    strcpy(mas[i].type, new_element.type);
    mas[i].price = new_element.price;
}

int main() {
    int i;

    // Initialize all counters in the inventory to 0
    for (i = 0; i < 20; i++) {
        mas[i].counter = 0;
    }

    while (1) {
        printf("Options:\n");
        printf("1. Add element\n");
        printf("2. Remove by name\n");
        printf("3. Remove by type\n");
        printf("4. Exit\n");

        int option;
        scanf("%d", &option);

        switch (option) {
            case 1:
                char name[20], type[20];
                double price;
                printf("Enter element name: ");
                scanf("%s", name);
                printf("Enter element type: ");
                scanf("%s", type);
                printf("Enter element price: ");
                scanf("%lf", &price);
                add_element(name, type, price);
                break;

            case 2:
                char remove_name[20];
                printf("Enter element name to remove: ");
                scanf("%s", remove_name);
                remove_by_name(remove_name);
                break;

            case 3:
                char remove_type[20];
                printf("Enter element type to remove: ");
                scanf("%s", remove_type);
                remove_by_type(remove_type);
                break;

            case 4:
                return 0;
        }
    }

    return 0;
}