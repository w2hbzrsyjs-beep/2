#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <stdio.h>

int write_line(FILE *out, const char *line, int newline,
               char command, const char *text, const char *replacement);

#endif
