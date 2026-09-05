// Created by afa on 03.09.2026.
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char str[1000];
char answ[1000][1000];

int is_palindrome(int i, int j) {
    while (i < j) {
        if (str[i] != str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int cmp(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

int main() {
    printf("Enter a string: ");
     fgets(str, sizeof(str), stdin);

    int len = strlen(str);
    int i = 0, cnt = 0;
    for (int j = 0; j <= len; j++) {
        if (str[j] == ' ' || str[j] == '\n' || str[j] == '\t' || str[j] == ',' || str[j] == '\0') {
            if (j > i) {
                if (is_palindrome(i, j - 1)) {
                    int k;
                    for (k = 0; k < j - i; k++) {
                        answ[cnt][k] = str[i + k];
                    }
                    answ[cnt][k] = '\0';
                    cnt++;
                }
            }
            i = j + 1;
        }
    }
    qsort(answ, cnt, sizeof(answ[0]), cmp);

    printf("\nThe sorted unique palindromes are:\n");
    for (int k = 0; k < cnt; k++) {
        if (k == 0 || strcmp(answ[k],  answ[k - 1]) != 0) {
            printf("%s\n", answ[k]);
        }
    }
    return 0;
}
