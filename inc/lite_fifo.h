/**
 * @file    lite_fifo.h
 * @brief   Lightweight FIFO (First-In-First-Out) buffer library.
 *
 * Provides:
 *   - Configurable FIFO size
 *   - Static or dynamic allocation
 *   - Optional overwrite on full
 *   - Thread/interrupt safe (depending on config)
 *
 * @author  HughWu
 * @date    2025-09-27
 * @version 1.0
 */

#ifndef __LITE_FIFO_H__
#define __LITE_FIFO_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "lite_fifo_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LITE_FIFO_MALLOC(s)    LITE_FIFO_USER_MALLOC(s)
#define LITE_FIFO_FREE(p)      LITE_FIFO_USER_FREE(p)
#define LITE_FIFO_LOCK()       LITE_FIFO_USER_LOCK()
#define LITE_FIFO_UNLOCK()     LITE_FIFO_USER_UNLOCK()

/**
 * @brief FIFO handle structure
 */
typedef struct {
    uint8_t *buf;       /**< FIFO buffer pointer */
    size_t size;        /**< FIFO buffer size */
    size_t head;        /**< Write index */
    size_t tail;        /**< Read index */
    size_t space;       /**< current free space */
} lite_fifo_t;

/**
 * @brief Initialize FIFO object
 *
 * @param fifo   Pointer to FIFO object
 * @param buf    Buffer pointer (ignored if dynamic allocation is enabled)
 * @param size   Buffer size (ignored if dynamic allocation is enabled)
 * @return true on success, false on failure
 */
bool lite_fifo_init(lite_fifo_t *fifo, uint8_t *buf, size_t size);

/**
 * @brief Deinitialize FIFO object
 *
 * @param fifo Pointer to FIFO object
 */
void lite_fifo_deinit(lite_fifo_t *fifo);

/**
 * @brief Put data into FIFO (variable length)
 *
 * @param fifo Pointer to FIFO object
 * @param data Pointer to data buffer to write
 * @param len  Number of bytes to write
 * @return Number of bytes actually written (may be less than len if FIFO full)
 */
size_t lite_fifo_put(lite_fifo_t *fifo, const uint8_t *data, size_t len);

/**
 * @brief Put data into FIFO (variable length)
 *
 * @param fifo Pointer to FIFO object
 * @param data Pointer to data buffer to write
 * @param len  Number of bytes to write
 * @return Number of bytes actually written (may be less than len if FIFO full)
 */
size_t lite_fifo_get(lite_fifo_t *fifo, uint8_t *data, size_t len);

/**
 * @brief Check if FIFO is empty
 *
 * @param fifo Pointer to FIFO object
 * @return true if empty, false otherwise
 */
bool lite_fifo_is_empty(lite_fifo_t *fifo);

/**
 * @brief Check if FIFO is full
 *
 * @param fifo Pointer to FIFO object
 * @return true if full, false otherwise
 */
bool lite_fifo_is_full(lite_fifo_t *fifo);

/**
 * @brief Get number of used elements in FIFO
 *
 * @param fifo Pointer to FIFO object
 * @return Number of elements currently stored
 */
size_t lite_fifo_count(lite_fifo_t *fifo);

/**
 * @brief Get free space available in FIFO
 *
 * @param fifo Pointer to FIFO object
 * @return Number of free slots
 */
size_t lite_fifo_space(lite_fifo_t *fifo);

#ifdef __cplusplus
}
#endif

#endif // __LITE_FIFO_H__
