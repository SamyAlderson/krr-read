#include "config.h"
#include "ringbuf.h"
#include "utils.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Bytes pulled from the input at once. Independent from the ring capacity. */
#define KRR_CHUNK 512u

static void usage(FILE *stream, const char *program)
{
    fprintf(stream,
            "usage: %s [-s SIZE] FILE\n"
            "\n"
            "Read FILE through a fixed-size ring buffer and write the bytes to\n"
            "standard output unchanged.\n"
            "\n"
            "options:\n"
            "  -s SIZE   ring buffer capacity in bytes (default %d)\n"
            "  -h        show this help and exit\n",
            program, KRR_RINGBUF_SIZE);
}

static int drain(FILE *out, struct krr_ringbuf *rb)
{
    char chunk[KRR_CHUNK];
    size_t count;

    while ((count = krr_ringbuf_read(rb, chunk, sizeof chunk)) > 0u) {
        if (fwrite(chunk, 1u, count, out) != count) {
            return -1;
        }
    }
    return 0;
}

static int pump(FILE *in, FILE *out, struct krr_ringbuf *rb)
{
    char chunk[KRR_CHUNK];
    size_t got;

    while ((got = fread(chunk, 1u, sizeof chunk, in)) > 0u) {
        size_t written = 0u;

        while (written < got) {
            size_t accepted = krr_ringbuf_write(rb, chunk + written, got - written);

            written += accepted;
            if (krr_ringbuf_is_full(rb)) {
                if (drain(out, rb) != 0) {
                    return -1;
                }
            } else if (accepted == 0u) {
                /* The buffer refused bytes without being full: unusable. */
                return -1;
            }
        }
    }
    if (ferror(in) != 0) {
        return -1;
    }
    return drain(out, rb);
}

int main(int argc, char **argv)
{
    const char *path = NULL;
    size_t capacity = (size_t)KRR_RINGBUF_SIZE;
    struct krr_ringbuf rb;
    char *storage;
    FILE *input;
    int status = 0;
    int i;

    for (i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (arg[0] == '-' && arg[1] != '\0') {
            if (strcmp(arg, "--help") == 0) {
                usage(stdout, argv[0]);
                return 0;
            }
            if (arg[1] == 'h' && arg[2] == '\0') {
                usage(stdout, argv[0]);
                return 0;
            }
            if (arg[1] == '-' && arg[2] == '\0') {
                /* End of options: everything after this point is a path. */
                for (i++; i < argc; i++) {
                    if (path != NULL) {
                        krr_error("only one input file is supported");
                        return 1;
                    }
                    path = argv[i];
                }
                break;
            }
            if (arg[1] == 's' && arg[2] == '\0') {
                if (i + 1 >= argc) {
                    krr_error("option '-s' requires a value");
                    usage(stderr, argv[0]);
                    return 2;
                }
                i += 1;
                if (krr_parse_size(argv[i], &capacity) != 0) {
                    krr_error("invalid ring buffer size '%s'", argv[i]);
                    return 2;
                }
                continue;
            }
            krr_error("unknown option '%s'", arg);
            usage(stderr, argv[0]);
            return 2;
        }
        if (path != NULL) {
            krr_error("only one input file is supported");
            return 1;
        }
        path = arg;
    }

    if (path == NULL) {
        usage(stderr, argv[0]);
        return 1;
    }

    storage = malloc(capacity);
    if (storage == NULL) {
        krr_error("cannot allocate %lu bytes", (unsigned long)capacity);
        return 1;
    }
    krr_ringbuf_init(&rb, storage, capacity);

    input = fopen(path, "rb");
    if (input == NULL) {
        krr_error("cannot open '%s': %s", path, strerror(errno));
        free(storage);
        return 1;
    }

    if (pump(input, stdout, &rb) != 0) {
        krr_error("failed to read '%s' or write to stdout", path);
        status = 1;
    }
    if (fclose(input) != 0 && status == 0) {
        krr_error("failed to close '%s'", path);
        status = 1;
    }
    if (fflush(stdout) != 0 && status == 0) {
        krr_error("failed to flush stdout");
        status = 1;
    }
    free(storage);
    return status;
}
