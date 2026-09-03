#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int* ma, int* ma1)
{
    int tmp = *ma;
    ma = ma1;
    *ma1 = tmp;
}

//
// Created by afa on 03.09.2026.
//
int main()
{
    int len;
    srand(time(NULL));
    scanf("%d", &len);
    int mas[len];
    for (int i = 0; i < len; i++)
    {
        mas[i] = rand();
        if (rand() % 2 == 0)mas[i] = -mas[i];
        if (rand() % 13 == 0)mas[i] = 0;
    }
    //bubble sort
    for (int i = 0; i < len; i++)
    {
        for (int j = 0; j < len - 1; j++)
        {
            // проверка сравнимости
            if (mas[j] * mas[j + 1] > 0)
            {
                if (abs(mas[j]) > abs(mas[j + 1]))
                    swap(&mas[j], &mas[j + 1]);
            }
        }
    }

    for (int i = 0; i < len; i++)printf("%d\n", mas[i]);
}
