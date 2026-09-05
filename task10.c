#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//
// Created by afa on 03.09.2026.
//
int* chek(char *st) {
    int len = strlen(st);
    int num_words = 0;
    char *word = strtok(st, " ");
    int *word_count = malloc((len / strlen(" ") + 1) * sizeof(int));
    if (word_count == NULL) {
        perror("Memory error");
        exit(EXIT_FAILURE);
    }

    while (word != NULL) {
        word_count[num_words] = 0;
        num_words++;
        char *next_word = strtok(NULL, " ");
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp((char*)word, (char*)word_count[i]) == 0) {
                break;
            }
        }
        if (i < num_words - 1) {
            word_count[i]++;
        } else {
            word_count[num_words - 1] = 1;
        }
    }

    return word_count;
}
int main()
{
    char st[2000];
    freopen("task10f1.txt", "r", stdin);
    freopen("task10f2.txt", "w", stdout);
    while (!fgets(st, 2000, stdin))
    {
        if (chek(st))puts(st);
    }

}