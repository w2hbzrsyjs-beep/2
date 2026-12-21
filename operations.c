#include "operations.h"
#include <string.h>

int write_line(FILE *out, const char *line, int newline,
               char command, const char *text, const char *replacement)
{
    if (command == 'd' && strstr(line, text))
        return 0;

    if (command == 'p')
        fputs(text, out);

    if (command == 'r') {
        size_t length = strlen(text);
        const char *match;
        while ((match = strstr(line, text)) != NULL) {
            fwrite(line, 1, match - line, out);
            fputs(replacement, out);
            // Продолжаем поиск в исходной строке после совпадения.
            line = match + length;
        }
    }

    fputs(line, out);
    if (command == 's')
        fputs(text, out);
    if (newline)
        fputc('\n', out);

    return ferror(out);
}
