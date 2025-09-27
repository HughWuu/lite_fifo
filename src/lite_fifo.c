/**
 * @file    lite_fifo.c
 * @brief   Implementation of lightweight FIFO (First-In-First-Out) buffer.
 *
 * Supports:
 *   - Static or dynamic buffer allocation
 *   - Overwrite or reject policy when full
 *   - Critical section protection
 * 
 * @author  HughWu
 * @date    2025-09-27
 * @version 1.0
 * 
 * @note
 *   - Requires lite_fifo_cfg.h for configuration.
 *   - Only lite_fifo.h should be included by application code.
 */

#include <string.h>
#include <stdlib.h>
#include "lite_fifo.h"

bool lite_fifo_init(lite_fifo_t *fifo, uint8_t *buf, size_t size)
{
    if (fifo == NULL) return false;

#if LITE_FIFO_DYNAMIC_ALLOC
    fifo->buf = (uint8_t *)LITE_FIFO_MALLOC(size);
#else
    fifo->buf = buf;
#endif
    if (fifo->buf == NULL) return false;

    fifo->size = size;
    fifo->space = size;
    fifo->head = 0;
    fifo->tail = 0;
    return true;
}

void lite_fifo_deinit(lite_fifo_t *fifo)
{
    if (fifo == NULL) return;

    if (fifo->buf) {
#if LITE_FIFO_DYNAMIC_ALLOC
        LITE_FIFO_FREE(fifo->buf);
#endif
        fifo->buf = NULL;
    }

    fifo->size = 0;
    fifo->space = 0;
    fifo->head = 0;
    fifo->tail = 0;
}

size_t lite_fifo_put(lite_fifo_t *fifo, const uint8_t *data, size_t len)
{
    if (!fifo || !fifo->buf || !data || len == 0) return 0;

    size_t w_len = 0;

    LITE_FIFO_LOCK();

    /* handle overwrite or trim */
    if (len > fifo->space) {
#if LITE_FIFO_OVERWRITE
        size_t overwrite = len - fifo->space;
        fifo->tail = (fifo->tail + overwrite) % fifo->size;
        fifo->space += overwrite;
#else
        len = fifo->space;
#endif
    }

    if (len > 0) {
        size_t first = (len <= fifo->size - fifo->head) ? len : fifo->size - fifo->head;
        memcpy(fifo->buf + fifo->head, data, first);

        size_t second = len - first;
        if (second) memcpy(fifo->buf, data + first, second);

        fifo->head = (fifo->head + len) % fifo->size;
        fifo->space -= len;
        w_len = len;
    }

    LITE_FIFO_UNLOCK();
    return w_len;
}

size_t lite_fifo_get(lite_fifo_t *fifo, uint8_t *data, size_t len)
{
    if (!fifo || !fifo->buf || !data || len == 0) return 0;

    size_t r_len = 0;
    size_t avail = fifo->size - fifo->space;

    LITE_FIFO_LOCK();

    if (len > avail) len = avail;
    if (len > 0) {
        size_t first = (len <= fifo->size - fifo->tail) ? len : fifo->size - fifo->tail;
        memcpy(data, fifo->buf + fifo->tail, first);

        size_t second = len - first;
        if (second) memcpy(data + first, fifo->buf, second);

        fifo->tail = (fifo->tail + len) % fifo->size;
        fifo->space += len;
        r_len = len;
    }

    LITE_FIFO_UNLOCK();
    return r_len;
}


bool lite_fifo_is_empty(lite_fifo_t *fifo)
{
    if (fifo == NULL) return true;

    return (fifo->space == fifo->size)? true:false;
}

bool lite_fifo_is_full(lite_fifo_t *fifo)
{
    if (fifo == NULL) return true;

    return (fifo->space == 0)? true:false;
}

size_t lite_fifo_count(lite_fifo_t *fifo)
{
    if (fifo == NULL) return 0;

    return fifo->size - fifo->space;
}

size_t lite_fifo_space(lite_fifo_t *fifo)
{
    if (fifo == NULL) return 0;

    return fifo->space;
}
