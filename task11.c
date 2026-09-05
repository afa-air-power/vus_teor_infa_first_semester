//
// Created by afa on 03.09.2026.
//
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

    printf("Element %s with type %s has been removed from the inventory.\n", mas[i].name, mas[i].type);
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
    struct element new_element = {*name, *type, price};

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
        if (strcmp(mas[i].type, type) == 0 && mas[i].price <= new_element.price && mas[i].counter == min_counter) {
            break;
        }
    }

    // Update the counter of the updated element
    mas[i].counter++;
    printf("Element %s with type %s has been added to the inventory.\n", new_element.name, new_element.type);

    // Add the new element's values to the array
    strcpy(mas[i].name, new_element.name);
    strcpy(mas[i].type, new_element.type);
    mas[i].price = new_element.price;
}

// Function to save the inventory to a binary file
void save_to_file() {
    FILE *file = fopen("inventory.bin", "wb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < 20 && mas[i].counter > 0; i++) {
        fwrite(&mas[i], sizeof(struct element), 1, file);
    }

    fclose(file);
    printf("Inventory saved to inventory.bin\n");
}

// Function to load the inventory from a binary file
void load_from_file() {
    FILE *file = fopen("inventory.bin", "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < 20 && mas[i].counter > 0; i++) {
        fread(&mas[i], sizeof(struct element), 1, file);
    }

    fclose(file);

    // Update counters and print the inventory
    printf("Inventory:\n");
    for (int i = 0; i < 20; i++) {
        if (mas[i].counter > 0) {
            printf("%s (%d): %s - %.2lf\n", mas[i].name, mas[i].counter, mas[i].type, mas[i].price);
        }
    }

    // Ask user for the number of elements to dump
    int num;
    printf("Enter the number of elements to dump (0-20): ");
    scanf("%d", &num);

    if (num < 1 || num > 20) {
        printf("Invalid input. Exiting.\n");
        exit(1);
    }

    for (int i = 0; i < num && mas[i].counter > 0; i++) {
        printf("%s (%d): %s - %.2lf\n", mas[i].name, mas[i].counter, mas[i].type, mas[i].price);
    }
}

// Function to dump the inventory to a text file
void dump_to_file() {
    // Ask user for the number of elements to dump
    int num;
    printf("Enter the number of elements to dump (0-20): ");
    scanf("%d", &num);

    if (num < 1 || num > 20) {
        printf("Invalid input. Exiting.\n");
        return;
    }

    for (int i = 0; i < num && mas[i].counter > 0; i++) {
        printf("%s (%d): %s - %.2lf\n", mas[i].name, mas[i].counter, mas[i].type, mas[i].price);
    }
}

// Function to display menu and handle user input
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
        printf("4. Save to file\n");
        printf("5. Load from file\n");
        printf("6. Dump to file\n");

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
                save_to_file();
                break;

            case 5:
                load_from_file();
                break;

            case 6:
                dump_to_file();
                break;
        }
    }

    return 0;
}