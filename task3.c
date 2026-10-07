#include <stdio.h>
#include <stdlib.h>
#include <tgmath.h>
//
// Created by afa on 03.09.2026.
//
double sum;
int len;
double min;
double control;

double myabs(double x) {
    if (x < 0)return -x;
    return x;
}

void f(double x, double epsilon) {
    min = x * x / (2 * 3 * 4);
    control = min;
    while (myabs(min) > epsilon) {
        len++;
        sum += min;
        min = -min * (x * x / ((2 * len + 3) * (2 * len + 4)));
    }
}

int main() {
    sum = 0;
    len = 1;
    min = 0;
    double x, a, e;
    printf("Введите: x, a, e\n");
    if (scanf("%lf %lf %lf", &x, &a, &e) != 3) {
        printf("Ошибка: неверный ввод\n");
        return 1;
    }
    if (e <= 0.00000001 / (1ull << 60)) {
        printf("Ошибка: точность должна быть > 0\n");
        return 1;
    }
    f(x, e);
    printf("Контрольное значение: %.12lf\n", control);
    printf("Точность   Сумма ряда   Последнее слагаемое   Число слагаемых\n");
    printf("%5lf %14.10lf %14.10lf %10d\n", e, sum, min, len);
    f(x, e / 10.0);
    printf("%5lf %14.10lf %14.10lf %10d\n", e / 10.0, sum, min, len);
    f(x, e / 100.0);
    printf("%5lf %14.10lf %14.10lf %10d\n", e / 100.0, sum, min, len);
}
