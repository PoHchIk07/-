#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

int main() {
    double h, pi, sum;
    int n;
    printf("Введите точность: ");
    n = 100;
    h = 1.0 / n;
    for (int i = 1; i < n; i++){
        sum = sum + 1.0 / (1 +  (i * h) * (i * h));
    }
    pi = 2 * h * (1 + 0.5 + 2 * sum);
    printf("%f", pi);
}

int main() {
    int n;
    int a[100];
    printf("Введите длину массива: ");
    scanf("%d", &n);
    if (n < 1 || n > 100) {
        printf("Неверная длина массива");
    }
    for (int i = 0; i < n; i++) {
        printf("Введите элемент %d: ", i + 1);
        scanf("%d", &a[i]);
    }
    for (int j = 1; j < n - 1; j++) {
        if (a[j] > a[j - 1] && a[j] > a[j + 1]) {
            printf("%d", a[j]);
        }
    }
}

int main() {
    int n;
    printf("Введите длину массива: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка: длина массива должна быть больше 0.\n");
        while (getchar() != '\n');
        return;
    }

    int *arr = (int *)malloc(n * sizeof(int));
    if (!arr) return;

    for (int i = 0; i < n; i++) {
        printf("Элемент A[%d] = ", i);
        if (scanf("%d", &arr[i]) != 1) {
            printf("Ошибка ввода элемента.\n");
            while (getchar() != '\n');
            free(arr);
            return;
        }
    }

    int max_len = 1, max_start = 0;
    int curr_len = 1, curr_start = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[i - 1]) {
            curr_len++;
            if (curr_len > max_len) {
                max_len = curr_len;
                max_start = curr_start;
            }
        } else {
            curr_len = 1;
            curr_start = i;
        }
    }

    printf("Максимальная строго возрастающая последовательность (длина %d): ", max_len);
    for (int i = max_start; i < max_start + max_len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
}

int main() {
    int choice;
    while (1) {

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            while (getchar() != '\n');
            continue;
        }
        if (choice == 0) break;
        if (choice == 1) run_task();
        else printf("Неверный пункт меню.\n");
    }
    return 0;
}

int reverse_number(int x) {
    int rev = 0;
    while (x > 0) {
        rev = rev * 10 + (x % 10);
        x /= 10;
    }
    return rev;
}

int main() {
    int A[30];
    srand((unsigned int)time(NULL));

    printf("Исходный массив A[30]:\n");
    for (int i = 0; i < 30; i++) {
        A[i] = 10 + rand() % (99999 - 10 + 1);
        printf("%6d ", A[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }

    printf("\nМассив после переворота цифр:\n");
    for (int i = 0; i < 30; i++) {
        A[i] = reverse_number(A[i]);
        printf("%6d ", A[i]);
        if ((i + 1) % 10 == 0) printf("\n");
    }
}

int main() {
    int choice;
    while (1) {

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            while (getchar() != '\n');
            continue;
        }
        if (choice == 0) break;
        if (choice == 1) run_task();
        else printf("Неверный пункт меню.\n");
    }
    return 0;
}