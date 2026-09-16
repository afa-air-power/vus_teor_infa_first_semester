#include <stdio.h>
#include <math.h>
//
// Created by afa on 03.09.2026.
//
double func(double x)
{

    if (x >= 4 || x < 0) x-=((int) x/4)*4;
    if (x < 0) x+=4;
    if (x < 2)
        return sqrt(1-((x - 1) * (x - 1)));

    if (x < 3)
    {
        return sqrt(1-((x - 3) * (x - 3)));
    }
    return x - 3;
}

int main()
{
    double a, b, n;
    printf("Введите начало полудиапозона, конец полудиапазона, чило контрольных точек");
    scanf("%lf%lf%lf", &a, &b, &n);
    double min = func(a),minx=a, max = func(a),maxx=a;
    printf("index \t\t x\t\t y\t\\tt min\t minx \t\t max\t maxx\n");
    for (int i = 0; i < n; i++)
    {
        double res = func(a + (b - a) / n * i);
        if (res < min)
        {
            min = res;
            minx = a + (b - a) / n * i;
        }
        if (res > max)
        {
            max = res;
            maxx = a + (b - a) / n * i;
        }
        printf("%d \t %lf \t%lf \t%lf \t%lf \t%lf \t%lf\n", i, a + (b - a) / n * i, res, min, minx, max,maxx);
    }
    return 0;
}
