#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main(void)
{
    double epsilon;
    printf("Введите точность расчёта: ");
    if (scanf("%lf", &epsilon) != 1 || epsilon <= 0.0) {
        printf("Точность должна быть положительным числом.\n");
        return 1;
    }

    unsigned long long n = 1;
    double pi;

    do {
        double h = 1.0 / (double)n;
        double sum = 1.0 + 0.5;

        for (unsigned long long i = 1; i < n; ++i) {
            double x = i * h;
            sum += 2.0 / (1.0 + x * x);
        }

        pi = 2.0 * h * sum;
        n *= 2;
    } while (fabs(pi - M_PI) >= epsilon && n < 1ULL << 40);

    printf("Приближённое pi: %.15f\n", pi);
    printf("M_PI:            %.15f\n", M_PI);
    printf("Ошибка:          %.15g\n", fabs(pi - M_PI));
    printf("Количество отрезков: %llu\n", n / 2);

    return 0;
}
