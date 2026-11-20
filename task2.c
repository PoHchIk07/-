#include <stdio.h>

int main(void)
{
    int n;
    printf("Введите длину массива: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Некорректная длина массива.\n");
        return 1;
    }

    int a[1000];
    if (n > 1000) {
        printf("Максимальная длина массива: 1000.\n");
        return 1;
    }

    printf("Введите элементы массива:\n");
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &a[i]) != 1) {
            printf("Ошибка ввода массива.\n");
            return 1;
        }
    }

    int count = 0;
    printf("Локальные максимумы: ");
    for (int i = 1; i < n - 1; ++i) {
        if (a[i] > a[i - 1] && a[i] > a[i + 1]) {
            if (count > 0) {
                printf(" ");
            }
            printf("%d", a[i]);
            ++count;
        }
    }
    if (count == 0) {
        printf("нет");
    }
    putchar('\n');

    return 0;
}
