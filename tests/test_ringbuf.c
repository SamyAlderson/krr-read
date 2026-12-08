#include "ringbuf.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond)                                                         \
    do {                                                                    \
        if (!(cond)) {                                                      \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            failures += 1;                                                  \
        }                                                                   \
    } while (0)

static void test_init_and_empty(void)
{
    struct krr_ringbuf rb;
    char storage[8];
    char byte = 'z';

    memset(storage, 'x', sizeof storage);
    krr_ringbuf_init(&rb, storage, sizeof storage);

    CHECK(krr_ringbuf_capacity(&rb) == sizeof storage);
    CHECK(krr_ringbuf_len(&rb) == 0u);
    CHECK(krr_ringbuf_is_empty(&rb));
    CHECK(!krr_ringbuf_is_full(&rb));
    CHECK(storage[0] == 'x');
    CHECK(!krr_ringbuf_get(&rb, &byte));
    CHECK(byte == 'z');
}

static void test_put_get(void)
{
    struct krr_ringbuf rb;
    char storage[4];
    char byte = '\0';

    krr_ringbuf_init(&rb, storage, sizeof storage);
    CHECK(krr_ringbuf_put(&rb, 'a'));
    CHECK(krr_ringbuf_put(&rb, 'b'));
    CHECK(krr_ringbuf_put(&rb, 'c'));
    CHECK(krr_ringbuf_len(&rb) == 3u);
    CHECK(krr_ringbuf_get(&rb, &byte) && byte == 'a');
    CHECK(krr_ringbuf_get(&rb, &byte) && byte == 'b');
    CHECK(krr_ringbuf_get(&rb, &byte) && byte == 'c');
    CHECK(krr_ringbuf_is_empty(&rb));
    CHECK(!krr_ringbuf_get(&rb, &byte));
}

static void test_wraparound(void)
{
    struct krr_ringbuf rb;
    char storage[4];
    char first = '\0';
    char out[5];

    krr_ringbuf_init(&rb, storage, sizeof storage);
    CHECK(krr_ringbuf_put(&rb, 'a'));
    CHECK(krr_ringbuf_put(&rb, 'b'));
    CHECK(krr_ringbuf_put(&rb, 'c'));
    CHECK(krr_ringbuf_get(&rb, &first) && first == 'a');
    CHECK(krr_ringbuf_get(&rb, NULL) == false);
    CHECK(krr_ringbuf_put(&rb, 'd'));
    CHECK(krr_ringbuf_put(&rb, 'e'));
    CHECK(krr_ringbuf_is_full(&rb));
    CHECK(!krr_ringbuf_put(&rb, 'f'));
    CHECK(krr_ringbuf_read(&rb, out, sizeof out) == 4u);
    CHECK(memcmp(out, "bcde", 4u) == 0);
    CHECK(krr_ringbuf_is_empty(&rb));
}

static void test_bulk(void)
{
    struct krr_ringbuf rb;
    char storage[8];
    char out[8];

    krr_ringbuf_init(&rb, storage, sizeof storage);
    CHECK(krr_ringbuf_write(&rb, "0123456789", 10u) == 8u);
    CHECK(krr_ringbuf_is_full(&rb));
    CHECK(krr_ringbuf_read(&rb, out, 4u) == 4u);
    CHECK(memcmp(out, "0123", 4u) == 0);
    CHECK(krr_ringbuf_write(&rb, "ij", 2u) == 2u);
    CHECK(krr_ringbuf_len(&rb) == 6u);
    CHECK(krr_ringbuf_read(&rb, out, sizeof out) == 6u);
    CHECK(memcmp(out, "4567ij", 6u) == 0);
    CHECK(krr_ringbuf_is_empty(&rb));
    CHECK(krr_ringbuf_read(&rb, out, sizeof out) == 0u);
}

static void test_clear_and_args(void)
{
    struct krr_ringbuf rb;
    char storage[4];
    char byte = '\0';

    krr_ringbuf_init(&rb, storage, sizeof storage);
    CHECK(krr_ringbuf_put(&rb, 'a'));
    krr_ringbuf_clear(&rb);
    CHECK(krr_ringbuf_is_empty(&rb));
    CHECK(krr_ringbuf_capacity(&rb) == sizeof storage);

    /* Zero capacity and NULL storage both produce an inert buffer. */
    krr_ringbuf_init(&rb, storage, 0u);
    CHECK(krr_ringbuf_capacity(&rb) == 0u);
    CHECK(!krr_ringbuf_is_full(&rb));
    CHECK(!krr_ringbuf_put(&rb, 'a'));
    CHECK(krr_ringbuf_write(&rb, "a", 1u) == 0u);
    CHECK(!krr_ringbuf_get(&rb, &byte));

    krr_ringbuf_init(&rb, NULL, sizeof storage);
    CHECK(krr_ringbuf_capacity(&rb) == 0u);
    CHECK(!krr_ringbuf_put(&rb, 'a'));

    /* NULL struct: accessors answer safely, mutators fail cleanly. */
    CHECK(krr_ringbuf_capacity(NULL) == 0u);
    CHECK(krr_ringbuf_len(NULL) == 0u);
    CHECK(krr_ringbuf_is_empty(NULL));
    CHECK(!krr_ringbuf_is_full(NULL));
    CHECK(!krr_ringbuf_put(NULL, 'a'));
    CHECK(krr_ringbuf_write(NULL, "a", 1u) == 0u);
    CHECK(!krr_ringbuf_get(NULL, &byte));
    krr_ringbuf_clear(NULL);

    /* NULL sources and destinations are refused, even on a live buffer. */
    krr_ringbuf_init(&rb, storage, sizeof storage);
    CHECK(krr_ringbuf_write(&rb, NULL, 1u) == 0u);
    CHECK(!krr_ringbuf_get(&rb, NULL));
}

static void test_strerror(void)
{
    CHECK(strcmp(krr_ringbuf_strerror(KRR_RINGBUF_OK), "success") == 0);
    CHECK(krr_ringbuf_strerror(KRR_RINGBUF_ERR_ARG) != NULL);
    CHECK(krr_ringbuf_strerror(KRR_RINGBUF_ERR_FULL) != NULL);
    CHECK(krr_ringbuf_strerror(KRR_RINGBUF_ERR_EMPTY) != NULL);
    CHECK(krr_ringbuf_strerror(KRR_RINGBUF_ERR_CAPACITY) != NULL);
    CHECK(krr_ringbuf_strerror(12345) != NULL);
}

int main(void)
{
    test_init_and_empty();
    test_put_get();
    test_wraparound();
    test_bulk();
    test_clear_and_args();
    test_strerror();

    if (failures != 0) {
        fprintf(stderr, "ringbuf: %d check(s) failed\n", failures);
        return 1;
    }
    printf("ringbuf: all checks passed\n");
    return 0;
}
