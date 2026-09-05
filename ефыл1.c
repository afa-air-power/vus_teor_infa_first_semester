#include <stdio.h>
#include <stdlib.h>
//
// Created by afa on 03.09.2026.
//
int is_polindrom(int a)
{
   if (a>999)
   {
       return a%10==(a/1000) && (a/10)%10==(a/100)%10;
   }
    if (a>99)
    {
        return a%10==(a/100)%10;
    }
    if (a>9)
    {
        return 1;
    }
}
int main()
{
    float a;
    scanf("%f", &a);
    a = a - (int)a;
    int t = 0;
    while (a!=0)
    {
        a *= 10;
        t += (int)a;
        a -= (int)a;
    }
    if (is_polindrom(t))
    {
        printf("It is a palindrome.\n");
    }
    else
    {
        printf("It is not a palindrome.\n");
    }
    return 0;
}
