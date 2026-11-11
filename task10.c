#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>

#define MAX_WORDS     200
#define MAX_WORD_LEN  100

typedef struct {
    char word[MAX_WORD_LEN];
    int  count;
} WordFreq;

/* ---------- нормализация одного токена ---------- */
static void clean_word(const char *src, char *dst, size_t dst_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 1 < dst_size; i++) {
        unsigned char c = (unsigned char)src[i];
        /* ASCII-буква/цифра либо любой байт UTF-8 (кириллица и т.п.) */
        if (isalnum(c) || c >= 0x80)
            dst[j++] = (char)tolower(c);
    }
    dst[j] = '\0';
}

/* ---------- чтение всего файла в память через fseek/fread ---------- */
/* Возвращает malloc-буфер, *out_size — размер; NULL при ошибке.
   Буфер всегда NUL-терминирован (размер + 1). */
static char *read_entire_file(const char *path, size_t *out_size) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;

    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    rewind(f);                       /* = fseek(f, 0, SEEK_SET) */

    char *buf = malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }

    size_t got = fread(buf, 1, (size_t)sz, f);
    fclose(f);

    if (got != (size_t)sz) { free(buf); return NULL; }
    buf[sz] = '\0';
    *out_size = (size_t)sz;
    return buf;
}

/* ---------- найти слово или добавить; вернуть новый unique_words_count ---------- */
static int find_or_add(WordFreq *list, int n, const char *word) {
    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].word, word) == 0) {
            list[i].count++;
            return n;
        }
    }
    if (n >= MAX_WORDS) {
        fprintf(stderr, "Переполнение freq_list (MAX_WORDS=%d)\n", MAX_WORDS);
        return n;
    }
    snprintf(list[n].word, MAX_WORD_LEN, "%s", word);
    list[n].count = 1;
    return n + 1;
}

/* ---------- обработка текста: токенизация + подсчёт ---------- */
static int process_text(char *text, WordFreq *freq_list) {
    int unique_words_count = 0;
    char *saveptr = NULL;

    for (char *token = strtok_r(text, " \t\n\r", &saveptr);
         token != NULL;
         token = strtok_r(NULL, " \t\n\r", &saveptr)) {

        char clean[MAX_WORD_LEN];
        clean_word(token, clean, sizeof clean);
        if (clean[0] == '\0') continue;

        unique_words_count = find_or_add(freq_list, unique_words_count, clean);
    }
    return unique_words_count;
}

/* ---------- вывод совпадений ---------- */
static void write_matches(FILE *fout, const WordFreq *freq_list,
                          int n, int target_count) {
    for (int i = 0; i < n; i++) {
        if (freq_list[i].count == target_count)
            fprintf(fout, "%s\n", freq_list[i].word);
    }
}

/* ---------- оркестратор ---------- */
void m(void) {
    setlocale(LC_ALL, "");

    int target_count;
    printf("сколько раз должны повторяться слова в строке?\n");
    if (scanf("%d", &target_count) != 1 || target_count <= 0) {
        fprintf(stderr, "Некорректный ввод\n");
        exit(EXIT_FAILURE);
    }

    size_t size = 0;
    char *text = read_entire_file("task10f1.txt", &size);
    if (!text) {
        perror("task10f1.txt");
        exit(EXIT_FAILURE);
    }

    FILE *fout = fopen("task10f2.txt", "w");
    if (!fout) {
        perror("task10f2.txt");
        free(text);
        exit(EXIT_FAILURE);
    }

    WordFreq freq_list[MAX_WORDS];
    int unique_words_count = process_text(text, freq_list);

    fprintf(stderr, "Прочитано %zu байт, уникальных слов: %d\n",
            size, unique_words_count);

    write_matches(fout, freq_list, unique_words_count, target_count);

    free(text);
    fclose(fout);
}

int main(void) {
    m();
    return 0;
}