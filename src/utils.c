#include "utils.h"

#include <errno.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void krr_error(const char *fmt, ...)
{
    va_list args;

    fputs("krr-read: ", stderr);
    if (fmt != NULL) {
        va_start(args, fmt);
        vfprintf(stderr, fmt, args);
        va_end(args);
    }
    fputc('\n', stderr);
}

int krr_parse_size(const char *text, size_t *out)
{
    const char *cursor;
    unsigned long long value;
    char *end = NULL;

    if (text == NULL || out == NULL || text[0] == '\0') {
        return -1;
    }
    /* Reject signs, whitespace and trailing units: only plain digits pass. */
    for (cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return -1;
        }
    }
    if (text[0] == '0' && text[1] == '\0') {
        return -1;
    }
    errno = 0;
    value = strtoull(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') {
        return -1;
    }
    if (value == 0ull || value > (unsigned long long)SIZE_MAX) {
        return -1;
    }
    *out = (size_t)value;
    return 0;
}
