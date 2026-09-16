#include <stdio.h>
#include <stdlib.h>
//
// Created by afa on 03.09.2026.
//
double sum;
int len;
double min;

void clac( double x, double epsilon)
{
    min = x*x/(2*3*4);
    while (abs(min)>epsilon )
    {
        len++;
        sum+=min;
        min=-min*x*x/((2*len+3)*(2*len+4));

    }

}
int main()
{
    sum=0,len=0,min=0;
    double x, epsilon;
    printf("Введите  x\n");
    scanf("%lf", &x);
    printf("Введите погрешность \n");
    scanf("%lf", &epsilon);
    clac(x,epsilon);
    printf(" Результат %lf\n Количество членов последовательности %d", x,len);

}