#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_SURNAME "Укажите фамилию"
#define STUDENT_NAME "Укажите имя"
#define STUDENT_GROUP "Укажите группу"
#define MAX_PATH_LENGTH 4096

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
    int ended_with_newline;
} LineBuffer;

typedef struct {
    size_t start;
    size_t length;
} Word;

static int read_line(FILE *stream, LineBuffer *line, int *has_line)
{
    int ch;
    line->length = 0;
    line->ended_with_newline = 0;
    *has_line = 0;

    while ((ch = fgetc(stream)) != EOF) {
        *has_line = 1;
        if (ch == '\n') {
            line->ended_with_newline = 1;
            break;
        }
        if (line->length + 1 >= line->capacity) {
            size_t new_capacity = line->capacity == 0 ? 128 : line->capacity * 2;
            if (new_capacity <= line->capacity) {
                return 0;
            }
            char *new_data = realloc(line->data, new_capacity);
            if (new_data == NULL) {
                return 0;
            }
            line->data = new_data;
            line->capacity = new_capacity;
        }
        line->data[line->length++] = (char)ch;
    }

    if (ferror(stream)) {
        return 0;
    }
    if (!*has_line) {
        return 1;
    }
    if (line->length > 0 && line->data[line->length - 1] == '\r') {
        --line->length;
    }
    if (line->length + 1 >= line->capacity) {
        size_t new_capacity = line->capacity == 0 ? 1 : line->capacity;
        char *new_data = realloc(line->data, new_capacity);
        if (new_data == NULL) {
            return 0;
        }
        line->data = new_data;
        line->capacity = new_capacity;
    }
    line->data[line->length] = '\0';
    return 1;
}

static int read_input(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        return 0;
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
        if (length > 0 && buffer[length - 1] == '\r') {
            buffer[--length] = '\0';
        }
        return 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
    if (length == capacity - 1) {
        fprintf(stderr, "Ввод слишком длинный.\n");
        return 0;
    }
    return 1;
}

static int parse_long(const char *text, long *value)
{
    char *end;
    errno = 0;
    *value = strtol(text, &end, 10);
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    return errno == 0 && end != text && *end == '\0';
}

static int parse_double(const char *text, double *value)
{
    char *end;
    errno = 0;
    *value = strtod(text, &end);
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    return errno == 0 && end != text && *end == '\0' && isfinite(*value);
}

static int read_positive_size(const char *prompt, size_t *value)
{
    char input[128];
    long parsed;

    if (!read_input(prompt, input, sizeof input) || !parse_long(input, &parsed) ||
        parsed < 1) {
        fprintf(stderr, "Некорректное значение: требуется целое число больше нуля.\n");
        return 0;
    }
    *value = (size_t)parsed;
    return 1;
}

static int read_path(const char *prompt, char path[MAX_PATH_LENGTH])
{
    if (!read_input(prompt, path, MAX_PATH_LENGTH)) {
        return 0;
    }
    if (path[0] == '\0') {
        fprintf(stderr, "Имя файла не должно быть пустым.\n");
        return 0;
    }
    return 1;
}

static void print_bar(unsigned char symbol, long double value,
                      long double maximum, long double total,
                      int show_percent)
{
    int stars_by_max = maximum > 0.0L
        ? (int)(value * 20.0L / maximum)
        : 0;
    int stars_by_total = total > 0.0L
        ? (int)(value * 50.0L / total)
        : 0;

    if (symbol == '\n') {
        printf("'\\n'");
    } else if (symbol == '\r') {
        printf("'\\r'");
    } else if (symbol == '\t') {
        printf("'\\t'");
    } else if (symbol == '\\') {
        printf("'\\\\'");
    } else if (symbol == '\'') {
        printf("'\\''");
    } else if (isprint(symbol)) {
        printf("'%c'", symbol);
    } else {
        printf("0x%02X", (unsigned int)symbol);
    }

    printf(" |");
    for (int i = 0; i < stars_by_max; ++i) {
        putchar('*');
    }
    printf(" |");
    for (int i = 0; i < stars_by_total; ++i) {
        putchar('*');
    }
    if (show_percent && total > 0.0L) {
        printf(" | %.2Lf%%", value * 100.0L / total);
    }
    putchar('\n');
}

static void print_histogram_header(void)
{
    puts("Символ | относительно максимума (5% = *) | относительно суммы (2% = *)");
}

static int task1(void)
{
    size_t n;
    char input[128];
    double *matrix = NULL;
    double *solution = NULL;
    double scale = 0.0;
    int status = 1;

    if (!read_positive_size("Количество неизвестных: ", &n)) {
        return 1;
    }
    if (n == SIZE_MAX ||
        n > (SIZE_MAX / sizeof *matrix) / (n + 1)) {
        fprintf(stderr, "Слишком большая система.\n");
        return 1;
    }

    matrix = malloc(n * (n + 1) * sizeof *matrix);
    solution = malloc(n * sizeof *solution);
    if (matrix == NULL || solution == NULL) {
        fprintf(stderr, "Не удалось выделить память для системы.\n");
        goto cleanup;
    }

    puts("Введите коэффициенты каждой строки, затем свободный член:");
    for (size_t row = 0; row < n; ++row) {
        for (size_t col = 0; col <= n; ++col) {
            printf("a[%zu][%zu] = ", row + 1, col + 1);
            if (!read_input("", input, sizeof input) ||
                !parse_double(input, &matrix[row * (n + 1) + col])) {
                fprintf(stderr, "Некорректный коэффициент.\n");
                goto cleanup;
            }
            double magnitude = fabs(matrix[row * (n + 1) + col]);
            if (col < n && magnitude > scale) {
                scale = magnitude;
            }
        }
    }

    if (scale == 0.0) {
        puts("Определитель матрицы коэффициентов равен нулю: решение невозможно.");
        status = 0;
        goto cleanup;
    }

    double determinant = 1.0;
    int determinant_sign = 1;
    for (size_t col = 0; col < n; ++col) {
        size_t pivot_row = col;
        for (size_t row = col + 1; row < n; ++row) {
            if (fabs(matrix[row * (n + 1) + col]) >
                fabs(matrix[pivot_row * (n + 1) + col])) {
                pivot_row = row;
            }
        }

        double pivot = matrix[pivot_row * (n + 1) + col];
        if (fabs(pivot) <= DBL_EPSILON * scale * (double)n * 16.0) {
            puts("Определитель матрицы коэффициентов равен нулю: решение невозможно.");
            status = 0;
            goto cleanup;
        }
        if (pivot_row != col) {
            for (size_t j = 0; j <= n; ++j) {
                double temporary = matrix[col * (n + 1) + j];
                matrix[col * (n + 1) + j] = matrix[pivot_row * (n + 1) + j];
                matrix[pivot_row * (n + 1) + j] = temporary;
            }
            determinant_sign = -determinant_sign;
        }
        pivot = matrix[col * (n + 1) + col];
        determinant *= pivot;

        for (size_t row = col + 1; row < n; ++row) {
            double factor = matrix[row * (n + 1) + col] / pivot;
            for (size_t j = col; j <= n; ++j) {
                matrix[row * (n + 1) + j] -=
                    factor * matrix[col * (n + 1) + j];
            }
        }
    }

    for (size_t reverse = n; reverse > 0; --reverse) {
        size_t row = reverse - 1;
        double rhs = matrix[row * (n + 1) + n];
        for (size_t col = row + 1; col < n; ++col) {
            rhs -= matrix[row * (n + 1) + col] * solution[col];
        }
        solution[row] = rhs / matrix[row * (n + 1) + row];
    }

    printf("Решение системы:\n");
    for (size_t i = 0; i < n; ++i) {
        printf("x[%zu] = %.10g\n", i + 1, solution[i]);
    }
    printf("Определитель: %.10g\n", determinant * determinant_sign);
    status = 0;

cleanup:
    free(matrix);
    free(solution);
    return status;
}

static int task2(void)
{
    char path[MAX_PATH_LENGTH];
    unsigned char *symbols = NULL;
    unsigned int *values = NULL;
    size_t count = 0;
    size_t capacity = 0;
    int status = 1;

    if (!read_path("Имя двоичного файла: ", path)) {
        return 1;
    }
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        perror("Не удалось открыть двоичный файл");
        return 1;
    }

    for (;;) {
        unsigned char symbol;
        unsigned int value;
        size_t got_symbol = fread(&symbol, sizeof symbol, 1, file);
        if (got_symbol == 0) {
            if (ferror(file)) {
                perror("Ошибка чтения файла");
                goto cleanup;
            }
            break;
        }
        if (fread(&value, sizeof value, 1, file) != 1) {
            fprintf(stderr, "Файл содержит неполную пару данных.\n");
            goto cleanup;
        }
        if (symbol > 127) {
            fprintf(stderr, "Файл содержит символ, не входящий в ASCII.\n");
            goto cleanup;
        }

        if (count == capacity) {
            size_t new_capacity = capacity == 0 ? 16 : capacity * 2;
            if (new_capacity < capacity ||
                new_capacity > SIZE_MAX / sizeof *symbols ||
                new_capacity > SIZE_MAX / sizeof *values) {
                fprintf(stderr, "Слишком большой файл.\n");
                goto cleanup;
            }
            unsigned char *new_symbols = malloc(new_capacity * sizeof *symbols);
            unsigned int *new_values = malloc(new_capacity * sizeof *values);
            if (new_symbols == NULL || new_values == NULL) {
                free(new_symbols);
                free(new_values);
                fprintf(stderr, "Не удалось выделить память.\n");
                goto cleanup;
            }
            if (count > 0) {
                memcpy(new_symbols, symbols, count * sizeof *symbols);
                memcpy(new_values, values, count * sizeof *values);
            }
            free(symbols);
            free(values);
            symbols = new_symbols;
            values = new_values;
            capacity = new_capacity;
        }
        symbols[count] = symbol;
        values[count] = value;
        ++count;
    }

    if (fclose(file) != 0) {
        perror("Ошибка закрытия файла");
        file = NULL;
        goto cleanup;
    }
    file = NULL;

    if (count == 0) {
        puts("Файл не содержит данных.");
        status = 0;
        goto cleanup;
    }

    long double maximum = 0.0L;
    long double total = 0.0L;
    for (size_t i = 0; i < count; ++i) {
        if ((long double)values[i] > maximum) {
            maximum = values[i];
        }
        total += values[i];
    }
    print_histogram_header();
    for (size_t i = 0; i < count; ++i) {
        print_bar(symbols[i], values[i], maximum, total, 0);
    }
    status = 0;

cleanup:
    if (file != NULL) {
        fclose(file);
    }
    free(symbols);
    free(values);
    return status;
}

static void print_character_name(FILE *file, unsigned int ch)
{
    switch (ch) {
    case '\n':
        fputs("\"\\n\"", file);
        break;
    case '\r':
        fputs("\"\\r\"", file);
        break;
    case '\t':
        fputs("\"\\t\"", file);
        break;
    case '\\':
        fputs("\"\\\\\"", file);
        break;
    case '"':
        fputs("\"\\\"\"", file);
        break;
    case ' ':
        fputs("\" \"", file);
        break;
    default:
        if (isprint((unsigned char)ch)) {
            fprintf(file, "\"%c\"", (int)ch);
        } else {
            fprintf(file, "\"0x%02X\"", ch);
        }
        break;
    }
}

static int task3(void)
{
    char input_path[MAX_PATH_LENGTH];
    char output_path[MAX_PATH_LENGTH];
    uint64_t *frequency = calloc(256, sizeof *frequency);
    uint64_t total = 0;
    int status = 1;

    if (frequency == NULL) {
        fprintf(stderr, "Не удалось выделить память для подсчёта частот.\n");
        return 1;
    }
    if (!read_path("Имя текстового файла: ", input_path) ||
        !read_path("Имя файла для процентов: ", output_path)) {
        goto cleanup;
    }

    FILE *input = fopen(input_path, "r");
    if (input == NULL) {
        perror("Не удалось открыть текстовый файл");
        goto cleanup;
    }
    int ch;
    while ((ch = fgetc(input)) != EOF) {
        if (frequency[(unsigned char)ch] == UINT64_MAX || total == UINT64_MAX) {
            fprintf(stderr, "Слишком большой файл для подсчёта частот.\n");
            fclose(input);
            goto cleanup;
        }
        ++frequency[(unsigned char)ch];
        ++total;
    }
    if (ferror(input)) {
        perror("Ошибка чтения текстового файла");
        fclose(input);
        goto cleanup;
    }
    if (fclose(input) != 0) {
        perror("Ошибка закрытия текстового файла");
        goto cleanup;
    }
    if (total == 0) {
        fprintf(stderr, "Исходный файл пуст.\n");
        goto cleanup;
    }

    FILE *output = fopen(output_path, "w");
    if (output == NULL) {
        perror("Не удалось создать файл процентов");
        goto cleanup;
    }

    long double maximum = 0.0L;
    for (unsigned int i = 0; i < 256; ++i) {
        if ((long double)frequency[i] > maximum) {
            maximum = (long double)frequency[i];
        }
    }
    print_histogram_header();
    for (unsigned int i = 0; i < 256; ++i) {
        if (frequency[i] != 0) {
            print_bar((unsigned char)i, frequency[i], maximum,
                      (long double)total, 1);
            print_character_name(output, i);
            fprintf(output, " \xE2\x80\x93 %.1Lf%%\n",
                    (long double)frequency[i] * 100.0L / (long double)total);
        }
    }
    if (fclose(output) != 0) {
        perror("Ошибка записи файла процентов");
        goto cleanup;
    }
    printf("Проценты записаны в файл: %s\n", output_path);
    status = 0;

cleanup:
    free(frequency);
    return status;
}

static int append_word(Word **words, size_t *count, size_t *capacity,
                       size_t start, size_t length)
{
    if (*count == *capacity) {
        size_t new_capacity = *capacity == 0 ? 16 : *capacity * 2;
        if (new_capacity < *capacity ||
            new_capacity > SIZE_MAX / sizeof **words) {
            return 0;
        }
        Word *new_words = realloc(*words, new_capacity * sizeof **words);
        if (new_words == NULL) {
            return 0;
        }
        *words = new_words;
        *capacity = new_capacity;
    }
    (*words)[*count].start = start;
    (*words)[*count].length = length;
    ++*count;
    return 1;
}

static int write_reflowed_line(FILE *output, const char *line, size_t length)
{
    Word *words = NULL;
    size_t word_count = 0;
    size_t word_capacity = 0;
    size_t position = 0;
    int result = 0;

    while (position < length) {
        while (position < length && isspace((unsigned char)line[position])) {
            ++position;
        }
        if (position == length) {
            break;
        }
        size_t start = position;
        while (position < length && !isspace((unsigned char)line[position])) {
            ++position;
        }
        if (position - start > 80) {
            fprintf(stderr, "Строка содержит слово длиннее 80 символов; "
                    "невозможно перенести его без разрыва.\n");
            goto cleanup;
        }
        if (!append_word(&words, &word_count, &word_capacity,
                         start, position - start)) {
            fprintf(stderr, "Не удалось выделить память для слов.\n");
            goto cleanup;
        }
    }

    size_t first = 0;
    while (first < word_count) {
        size_t end = first;
        size_t word_lengths = 0;
        while (end < word_count) {
            size_t candidate_length = word_lengths + words[end].length;
            size_t candidate_words = end - first + 1;
            size_t minimum_line_length = candidate_length + candidate_words - 1;
            if (minimum_line_length > 80) {
                break;
            }
            word_lengths = candidate_length;
            ++end;
        }

        size_t words_in_line = end - first;
        int is_last_line = end == word_count;
        size_t gaps = words_in_line > 0 ? words_in_line - 1 : 0;
        size_t spaces = gaps == 0 ? 0 : (80 - word_lengths) / gaps;
        size_t extra_spaces = gaps == 0 ? 0 : (80 - word_lengths) % gaps;

        for (size_t i = first; i < end; ++i) {
            fwrite(line + words[i].start, 1, words[i].length, output);
            if (i + 1 < end) {
                size_t gap_spaces = is_last_line ? 1 : spaces;
                if (!is_last_line && i - first < extra_spaces) {
                    ++gap_spaces;
                }
                for (size_t j = 0; j < gap_spaces; ++j) {
                    putc(' ', output);
                }
            }
        }
        putc('\n', output);
        first = end;
    }

    if (ferror(output)) {
        perror("Ошибка записи выходного файла");
        goto cleanup;
    }
    result = 1;

cleanup:
    free(words);
    return result;
}

static int task4(void)
{
    char input_path[MAX_PATH_LENGTH];
    char output_path[MAX_PATH_LENGTH];
    LineBuffer line = {NULL, 0, 0, 0};
    int status = 1;

    if (!read_path("Имя исходного файла: ", input_path) ||
        !read_path("Имя нового файла: ", output_path)) {
        goto cleanup;
    }
    if (strcmp(input_path, output_path) == 0) {
        fprintf(stderr, "Имена исходного и нового файлов должны различаться.\n");
        goto cleanup;
    }

    FILE *input = fopen(input_path, "r");
    if (input == NULL) {
        perror("Не удалось открыть исходный файл");
        goto cleanup;
    }
    FILE *output = fopen(output_path, "w");
    if (output == NULL) {
        perror("Не удалось создать новый файл");
        fclose(input);
        goto cleanup;
    }

    int has_line;
    for (;;) {
        if (!read_line(input, &line, &has_line)) {
            fprintf(stderr, "Ошибка чтения строки или выделения памяти.\n");
            fclose(input);
            fclose(output);
            goto cleanup;
        }
        if (!has_line) {
            break;
        }
        if (line.length < 80) {
            if (line.length > 0) {
                fwrite(line.data, 1, line.length, output);
            }
            if (line.ended_with_newline) {
                putc('\n', output);
            }
        } else if (!write_reflowed_line(output, line.data, line.length)) {
            fclose(input);
            fclose(output);
            goto cleanup;
        }
    }
    if (ferror(input)) {
        perror("Ошибка чтения исходного файла");
        fclose(input);
        fclose(output);
        goto cleanup;
    }
    if (ferror(output)) {
        perror("Ошибка записи нового файла");
        fclose(input);
        fclose(output);
        goto cleanup;
    }
    if (fclose(input) != 0) {
        perror("Ошибка закрытия исходного файла");
        fclose(output);
        goto cleanup;
    }
    if (fclose(output) != 0) {
        perror("Ошибка закрытия нового файла");
        goto cleanup;
    }
    printf("Обработанный текст записан в файл: %s\n", output_path);
    status = 0;

cleanup:
    free(line.data);
    return status;
}

static int run_task(long number)
{
    switch (number) {
    case 1:
        return task1();
    case 2:
        return task2();
    case 3:
        return task3();
    case 4:
        return task4();
    default:
        fprintf(stderr, "Задания с номером %ld нет. Допустимо: 1–4.\n", number);
        return 1;
    }
}

int main(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "-n") == 0) {
        long task_number;
        if (!parse_long(argv[2], &task_number) ||
            task_number < 1 || task_number > 4) {
            fprintf(stderr, "Использование: %s -n <номер задания 1–4>\n", argv[0]);
            return 1;
        }
        return run_task(task_number);
    }
    if (argc != 1) {
        fprintf(stderr, "Использование: %s [-n <номер задания 1–4>]\n", argv[0]);
        return 1;
    }

    for (;;) {
        char input[128];
        long choice;
        printf("\nЛабораторная работа\n");
        printf("Студент: %s %s, группа: %s\n",
               STUDENT_SURNAME, STUDENT_NAME, STUDENT_GROUP);
        puts("1. Решение системы методом Гаусса");
        puts("2. Гистограмма данных из двоичного файла");
        puts("3. Частоты символов текстового файла");
        puts("4. Перенос и выравнивание текста");
        puts("0. Выход");
        if (!read_input("Выберите пункт меню: ", input, sizeof input)) {
            return 1;
        }
        if (!parse_long(input, &choice) || choice < 0 || choice > 4) {
            fprintf(stderr, "Некорректный пункт меню. Введите число от 0 до 4.\n");
            continue;
        }
        if (choice == 0) {
            break;
        }
        if (run_task(choice) != 0) {
            puts("Задание завершилось с ошибкой.");
        }
    }
    return 0;
}