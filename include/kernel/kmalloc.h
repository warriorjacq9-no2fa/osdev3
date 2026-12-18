#ifndef KMALLOC_H
#define KMALLOC_H

#include <stddef.h>

/**
 * @file kmalloc.h
 * @brief Kernel memory allocation
 */

#define MEM_PRESENT 0x01
#define MEM_RW      0x02
#define MEM_USER    0x04

/**
 * Allocate a block of memory.
 * Uses a boundary tag method
 * @param size Size in bytes
 * @param flags One or more of the above flags, OR'd together
 * @return Address of allocated memory
 */
void* kmalloc(size_t size, char flags);

/**
 * Check if address is in the user heap
 * @param addr Address to check
 * @return 1 if in the user heap, 0 otherwise
 */
int __kmem_is_user(void* addr);

/**
 * Free a block of memory.
 * Coalesces/merges neighboring blocks of freed memory
 * @param addr Address to free
 */
void kfree(void* addr);

#endif