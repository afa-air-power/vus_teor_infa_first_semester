#include <stdio.h>
//
// Created by afa on 21.10.2026.
//
int main() {
    int sum=0;
    char c;
    while((c=getchar())!=EOF) {
        if (c>'9')continue;
        if (c<'0')continue;
        sum=sum+(c-'0');
    }
    printf("%d\n",sum);
}