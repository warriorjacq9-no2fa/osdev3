#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stdint.h>
#include <stddef.h>

/**
 * @file ringbuffer.h
 * @brief Ringbuffer FIFO library.
 */

/**
 * Represents a ringbuffer
 */
typedef struct ringbuffer {
    uint8_t *data; ///< Pointer to the data buffer associated with this ringbuffer
    size_t head; ///< Index after the most recent data
    size_t tail; ///< Index of the least recent data
    size_t size; ///< Total number of elements
    size_t elem_size; ///< Size of each element in bytes
} ringbuffer_t;

/**
 * Initialize a ringbuffer, using the data buffer pointed to by `data`
 * @param rb Ringbuffer struct to initialize
 * @param data Data buffer to use
 * @param size Total number of elements
 * @param elem_size Size of each element in bytes
 */
void rb_init(ringbuffer_t *rb, void *data, size_t size, size_t elem_size);

/**
 * Check if ringbuffer is empty
 * @param rb Ringbuffer to check
 * @return 1 if empty, 0 otherwise
 */
int rb_empty(ringbuffer_t *rb);

/**
 * Check if ringbuffer is full
 * @param rb Ringbuffer to check
 * @return 1 if full, 0 otherwise
 */
int rb_full(ringbuffer_t *rb);

/**
 * Put an element into the ringbuffer
 * @param rb Ringbuffer to modify
 * @param elem Element to insert (copied)
 * @return 0 on success, 1 on failure
 */
int rb_put(ringbuffer_t *rb, const void *elem);

/**
 * Pop an element from the ringbuffer
 * @param rb Ringbuffer to modify
 * @param elem Buffer to copy element into
 * @return 0 on success, 1 on failure
 */
int rb_get(ringbuffer_t *rb, void *elem);

#endif