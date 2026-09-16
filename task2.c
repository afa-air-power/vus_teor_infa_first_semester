#include <stdio.h>
#include <math.h>
//
// Created by afa on 03.09.2026.
//
double func(double x)
{
    int offset = x;
    if (offset < 0)
    {
        x -= (offset/4)*4;
    }
    else
    {
        if (offset > 4)
        {
            x -= (offset/4)*4 + 4;
        }
    }
    if (x < 2)
    {
        return sqrt((x - 1) * (x - 1));
    }
    if (x < 3)
    {
        return sqrt((x - 3) * (x - 3));
    }
    return x - 3;
}

int main()
{
    double a, b, n;
    scanf("%lf%lf%lf", &a, &b, &n);
    double min = func(a), max = func(a);
    printf("index \t\t x\t\t y\t\t min\t\t max\n");
    for (int i = 0; i < n; i++)
    {
        double res = func(a + (b - a) / n * i);
        min = min < res ? min : res;
        max = max > res ? max : res;
        printf("%d \t %lf \t%lf \t%lf \t%lf \n", i, a + (b - a) / n * i, res, min, max);
    }
    return 0;
}
