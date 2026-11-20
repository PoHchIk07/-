#include "stdio.h"
#include "string.h"

int main(void)
{
    char text[4096];
    printf("Введите строку со словами через пробелы:\n");
    if (fgets(text, sizeof text, stdin) == NULL) {
        printf("Ошибка ввода.\n");
        return 1;
    }
    text[strcspn(text, "\r\n")] = '\0';

    int remaining = 1;
    while (remaining) {
        remaining = 0;
        char *best = NULL;
        int best_length = 0;

        char *p = text;
        while (*p != '\0') {
            while (*p == ' ') {
                ++p;
            }
            if (*p == '\0') {
                break;
            }

            char *start = p;
            while (*p != ' ' && *p != '\0') {
                ++p;
            }
            int length = (int)(p - start);
            remaining = 1;

            if (best == NULL || length < best_length) {
                best = start;
                best_length = length;
            }
        }

        if (best != NULL) {
            char *end = best + best_length;
            for (char *q = best; q < end; ++q) {
                putchar(*q);
                *q = ' ';
            }
            putchar('\n');
        }
    }

    return 0;
}
