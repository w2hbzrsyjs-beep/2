#include "operations.h"
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

static int process(FILE *in, FILE *out, char command,
                   const char *text, const char *replacement)
{
    size_t capacity = 256, length = 0;
    char *line = malloc(capacity);
    if (!line) {
        perror("malloc");
        return 1;
    }

    int failed = 0;
    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (ch == '\n') {
            line[length] = '\0';
            if (write_line(out, line, 1, command, text, replacement))
                break;
            length = 0;
        } else {
            if (length == capacity - 1) {
                char *larger = realloc(line, capacity * 2);
                if (!larger) {
                    perror("realloc");
                    failed = 1;
                    break;
                }
                line = larger;
                capacity *= 2;
            }
            line[length++] = ch;
        }
    }

    if (feof(in) && length > 0) {
        line[length] = '\0';
        write_line(out, line, 0, command, text, replacement);
    }
    free(line);
    if (ferror(in) || ferror(out)) {
        perror(ferror(in) ? "Read" : "Write");
        return 1;
    }
    return failed;
}

int main(int argc, char **argv)
{
    if (argc < 4 || strlen(argv[2]) != 2 || argv[2][0] != '-' ||
        !strchr("rdps", argv[2][1]) || argc != (argv[2][1] == 'r' ? 5 : 4)) {
        fprintf(stderr, "Usage: %s FILE -r OLD NEW | FILE -d/-p/-s TEXT\n", argv[0]);
        return 1;
    }
    char command = argv[2][1];
    if ((command == 'r' || command == 'd') && argv[3][0] == '\0') {
        fprintf(stderr, "Empty search pattern\n");
        return 1;
    }

    const char *path = argv[1];
    FILE *in = fopen(path, "rb");
    if (!in) {
        perror(path);
        return 1;
    }

    char *tmp = malloc(strlen(path) + sizeof ".tmp");
    if (!tmp) {
        perror("malloc");
        fclose(in);
        return 1;
    }
    sprintf(tmp, "%s.tmp", path);
    // Режим x защищает уже существующий временный файл от перезаписи.
    FILE *out = fopen(tmp, "wbx");
    if (!out) {
        perror(tmp);
        fclose(in);
        free(tmp);
        return 1;
    }

    int failed = process(in, out, command, argv[3], argv[4]);
    if (fclose(in) != 0) {
        perror("Close input");
        failed = 1;
    }
    if (fclose(out) != 0) {
        perror("Write");
        failed = 1;
    }

    // Заменяем оригинал только после успешной записи и закрытия файлов.
    if (!failed) {
#ifdef _WIN32
        if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) {
            fprintf(stderr, "Cannot replace file: %lu\n", GetLastError());
            failed = 1;
        }
#else
        if (rename(tmp, path) != 0) {
            perror("rename");
            failed = 1;
        }
#endif
    }
    if (failed)
        remove(tmp);
    free(tmp);
    return failed;
}
