#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int reverse_number(int value)
{
    int result = 0;
    while (value > 0) {
        result = result * 10 + value % 10;
        value /= 10;
    }
    return result;
}

int main(void)
{
    int a[30];
    srand((unsigned)time(NULL));

    for (int i = 0; i < 30; ++i) {
        a[i] = 10 + rand() % (99999 - 10 + 1);
    }

    printf("Исходный массив:\n");
    for (int i = 0; i < 30; ++i) {
        printf("%d ", a[i]);
    }
    putchar('\n');

    for (int i = 0; i < 30; ++i) {
        a[i] = reverse_number(a[i]);
    }

    printf("Перевёрнутый массив:\n");
    for (int i = 0; i < 30; ++i) {
        printf("%d ", a[i]);
    }
    putchar('\n');

    return 0;
}
