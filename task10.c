#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>

#define MAX_WORDS 200
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFreq;

static void clean_word(const char *src, char *dst, size_t dst_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 1 < dst_size; i++) {
        unsigned char c = (unsigned char) src[i];
        if ((c != ' ') && (c != '\t') && (c != '\n') && (c != '\r') && (c != ',')) {
        }
        dst[j++] = (char) tolower(c);
    }
    dst[j] = '\0';
}

void m();

int main() {
    m();
}

void m(void) {
    setlocale(LC_ALL, "");
    int target_count;
    printf("сколько раз должны повторяться слова в строке?\n");
    if (scanf("%d", &target_count) != 1 || target_count <= 0) {
        fprintf(stderr, "Некорректный ввод\n");
        exit(-1);
    }

    FILE *fin = fopen("task10f1.txt", "r");
    FILE *fout = fopen("task10f2.txt", "w");
    WordFreq freq_list[MAX_WORDS];
    int unique_words_count = 0;
    char line[2000];

    while (fgets(line, sizeof line, fin) != NULL) {
        char *saveptr = NULL;
        for (char *token = strtok_r(line, " \t\n\r", &saveptr);
             token != NULL;
             token = strtok_r(NULL, " \t\n\r", &saveptr)) {
            char clean[MAX_WORD_LEN];
            clean_word(token, clean, sizeof clean);
            if (clean[0] == '\0') continue;

            int found = 0;
            for (int i = 0; i < unique_words_count; i++) {
                if (strcmp(freq_list[i].word, clean) == 0) {
                    freq_list[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (unique_words_count >= MAX_WORDS) {
                    fprintf(stderr, "Переполнение freq_list\n");
                    break;
                }
                snprintf(freq_list[unique_words_count].word, MAX_WORD_LEN, "%s", clean);
                freq_list[unique_words_count].count = 1;
                unique_words_count++;
            }
        }
    }

    for (int i = 0; i < unique_words_count; i++) {
        printf("%s %d", freq_list[i].word, freq_list[i].count);
        if (freq_list[i].count == target_count) {
            fprintf(fout, "%s\n", freq_list[i].word);
        }
    }
    fclose(fin);
    fclose(fout);
}
