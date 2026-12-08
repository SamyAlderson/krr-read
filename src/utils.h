#ifndef KRR_UTILS_H
#define KRR_UTILS_H

#include <stddef.h>

/* Print a formatted diagnostic to stderr, prefixed with "krr-read: ". */
void krr_error(const char *fmt, ...);

/*
 * Parse a strictly positive decimal byte count.
 * Returns 0 on success and -1 on any invalid input (empty, non-digit,
 * overflow or zero). The output value is left untouched on failure.
 */
int krr_parse_size(const char *text, size_t *out);

#endif
