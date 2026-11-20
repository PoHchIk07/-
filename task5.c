#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static char shift_letter(char letter, int shift)
{
    if (letter >= 'A' && letter <= 'Z') {
        return (char)('A' + (letter - 'A' + shift + 26) % 26);
    }
    if (letter >= 'a' && letter <= 'z') {
        return (char)('a' + (letter - 'a' + shift + 26) % 26);
    }
    return letter;
}

int main(void)
{
    char text[1000];
    printf("Введите строку:\n");
    if (fgets(text, sizeof text, stdin) == NULL) {
        printf("Ошибка ввода.\n");
        return 1;
    }
    text[strcspn(text, "\r\n")] = '\0';

    if (isalpha((unsigned char)text[0])) {
        srand((unsigned)time(NULL));
        int key = 1 + rand() % 9;
        for (char *p = text; *p != '\0'; ++p) {
            if (isalpha((unsigned char)*p)) {
                *p = shift_letter(*p, key);
            }
        }
        printf("Зашифрованная строка: %s\n", text);
        printf("Ключ: %d\n", key);
    } else if (isdigit((unsigned char)text[0])) {
        int key = text[0] - '0';
        char *source = text + 1;
        for (char *p = source; *p != '\0'; ++p) {
            if (isalpha((unsigned char)*p)) {
                *p = shift_letter(*p, -key);
            }
        }
        printf("Расшифрованная строка: %s\n", source);
        printf("Ключ: %d\n", key);
    } else {
        printf("Строка должна начинаться с буквы или цифры.\n");
    }

    return 0;
}
