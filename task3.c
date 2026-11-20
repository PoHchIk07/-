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

    int best_start = 0;
    int best_length = 1;
    int current_start = 0;
    int current_length = 1;

    for (int i = 1; i < n; ++i) {
        if (a[i] > a[i - 1]) {
            ++current_length;
        } else {
            if (current_length > best_length) {
                best_start = current_start;
                best_length = current_length;
            }
            current_start = i;
            current_length = 1;
        }
    }
    if (current_length > best_length) {
        best_start = current_start;
        best_length = current_length;
    }

    printf("Самая длинная последовательность: ");
    for (int i = 0; i < best_length; ++i) {
        printf("%d", a[best_start + i]);
        if (i + 1 < best_length) {
            printf(" ");
        }
    }
    printf("\nДлина: %d\n", best_length);

    return 0;
}
