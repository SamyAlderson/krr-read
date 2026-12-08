#include "ringbuf.h"

/* A buffer is usable only when it owns storage and has room for at least one byte. */
static bool krr_ringbuf_ready(const struct krr_ringbuf *rb)
{
    return rb != NULL && rb->data != NULL && rb->capacity > 0u;
}

void krr_ringbuf_init(struct krr_ringbuf *rb, char *storage, size_t capacity)
{
    if (rb == NULL) {
        return;
    }
    rb->head = 0u;
    rb->tail = 0u;
    rb->len = 0u;
    if (storage == NULL || capacity == 0u) {
        rb->data = NULL;
        rb->capacity = 0u;
        return;
    }
    rb->data = storage;
    rb->capacity = capacity;
}

size_t krr_ringbuf_capacity(const struct krr_ringbuf *rb)
{
    return krr_ringbuf_ready(rb) ? rb->capacity : 0u;
}

size_t krr_ringbuf_len(const struct krr_ringbuf *rb)
{
    return krr_ringbuf_ready(rb) ? rb->len : 0u;
}

bool krr_ringbuf_is_empty(const struct krr_ringbuf *rb)
{
    return !krr_ringbuf_ready(rb) || rb->len == 0u;
}

bool krr_ringbuf_is_full(const struct krr_ringbuf *rb)
{
    return krr_ringbuf_ready(rb) && rb->len == rb->capacity;
}

bool krr_ringbuf_put(struct krr_ringbuf *rb, char byte)
{
    if (!krr_ringbuf_ready(rb) || rb->len == rb->capacity) {
        return false;
    }
    rb->data[rb->head] = byte;
    rb->head = (rb->head + 1u) % rb->capacity;
    rb->len += 1u;
    return true;
}

size_t krr_ringbuf_write(struct krr_ringbuf *rb, const char *src, size_t count)
{
    size_t written = 0u;

    if (!krr_ringbuf_ready(rb) || src == NULL) {
        return 0u;
    }
    while (written < count && rb->len < rb->capacity) {
        rb->data[rb->head] = src[written];
        rb->head = (rb->head + 1u) % rb->capacity;
        rb->len += 1u;
        written += 1u;
    }
    return written;
}

bool krr_ringbuf_get(struct krr_ringbuf *rb, char *byte)
{
    if (!krr_ringbuf_ready(rb) || rb->len == 0u || byte == NULL) {
        return false;
    }
    *byte = rb->data[rb->tail];
    rb->tail = (rb->tail + 1u) % rb->capacity;
    rb->len -= 1u;
    return true;
}

size_t krr_ringbuf_read(struct krr_ringbuf *rb, char *dst, size_t count)
{
    size_t copied = 0u;

    if (!krr_ringbuf_ready(rb) || dst == NULL) {
        return 0u;
    }
    while (copied < count && rb->len > 0u) {
        dst[copied] = rb->data[rb->tail];
        rb->tail = (rb->tail + 1u) % rb->capacity;
        rb->len -= 1u;
        copied += 1u;
    }
    return copied;
}

void krr_ringbuf_clear(struct krr_ringbuf *rb)
{
    if (!krr_ringbuf_ready(rb)) {
        return;
    }
    rb->head = 0u;
    rb->tail = 0u;
    rb->len = 0u;
}

const char *krr_ringbuf_strerror(int code)
{
    switch (code) {
    case KRR_RINGBUF_OK:
        return "success";
    case KRR_RINGBUF_ERR_ARG:
        return "invalid argument";
    case KRR_RINGBUF_ERR_FULL:
        return "ring buffer is full";
    case KRR_RINGBUF_ERR_EMPTY:
        return "ring buffer is empty";
    case KRR_RINGBUF_ERR_CAPACITY:
        return "invalid ring buffer capacity";
    default:
        return "unknown ring buffer error";
    }
}
