#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double sum, last, control;
int len;

void f(double x, double a, double e) {
    last = cos(a) + x*sin(a);
    control = last;
    sum = last;
    while (abs(last) > e) {
        last = -x*x*last/((len*2-1)*len*2);
        sum += last;
        len += 1;
    }
}

int main() {
    sum = 0; len = 1; last = 0;
    double x, a, e;
    printf("Введите: x, a, e\n");
    if (scanf("%lf %lf %lf", &x, &a, &e) != 3) {
        printf("Ошибка: неверный ввод\n");
        return 1;
    }
    if (e <= 0.0) {
        printf("Ошибка: точность должна быть > 0\n");
        return 1;
    }
    f(x, a, e);
    printf("Контрольное значение: %.12lf\n", control);
    printf("Точность   Сумма ряда   Последнее слагаемое   Число слагаемых\n");
    printf("%5lf %14.10lf %14.10lf %10d\n", e, sum, last, len);
    f(x, a, e/10.0);
    printf("%5lf %14.10lf %14.10lf %10d\n", e/10.0, sum, last, len);
    f(x, a, e/100.0);
    printf("%5lf %14.10lf %14.10lf %10d\n", e/100.0, sum, last, len);
}