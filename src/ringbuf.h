#ifndef KRR_RINGBUF_H
#define KRR_RINGBUF_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Fixed-capacity ring buffer over caller-provided storage.
 *
 * The buffer never allocates: pass a byte array to krr_ringbuf_init and the
 * ring wraps inside those `capacity` bytes. A zero-value struct is inert:
 * every accessor accepts NULL, and every mutator fails cleanly.
 */
struct krr_ringbuf {
    char *data;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t len;
};

enum {
    KRR_RINGBUF_OK = 0,
    KRR_RINGBUF_ERR_ARG = -1,
    KRR_RINGBUF_ERR_FULL = -2,
    KRR_RINGBUF_ERR_EMPTY = -3,
    KRR_RINGBUF_ERR_CAPACITY = -4
};

void krr_ringbuf_init(struct krr_ringbuf *rb, char *storage, size_t capacity);

size_t krr_ringbuf_capacity(const struct krr_ringbuf *rb);
size_t krr_ringbuf_len(const struct krr_ringbuf *rb);
bool krr_ringbuf_is_empty(const struct krr_ringbuf *rb);
bool krr_ringbuf_is_full(const struct krr_ringbuf *rb);

/* Write one byte. Returns false when the buffer is full or unusable. */
bool krr_ringbuf_put(struct krr_ringbuf *rb, char byte);

/* Write up to `count` bytes. Returns how many were accepted. */
size_t krr_ringbuf_write(struct krr_ringbuf *rb, const char *src, size_t count);

/* Read one byte. Returns false when the buffer is empty or unusable. */
bool krr_ringbuf_get(struct krr_ringbuf *rb, char *byte);

/* Read up to `count` bytes. Returns how many were copied. */
size_t krr_ringbuf_read(struct krr_ringbuf *rb, char *dst, size_t count);

/* Drop the contents without touching the underlying storage. */
void krr_ringbuf_clear(struct krr_ringbuf *rb);

/* Human readable message for a KRR_RINGBUF_* code. */
const char *krr_ringbuf_strerror(int code);

#endif
