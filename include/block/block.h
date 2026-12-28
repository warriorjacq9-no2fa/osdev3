#ifndef BLOCK_H
#define BLOCK_H

#include <drivers/drivers.h>
#include <stddef.h>

/**
 * @file block.h
 * @brief Block (storage) device abstraction layer
 */

struct block_dev;

/**
 * Functions associated with a block device
 */
struct block_ops {
    /**
     * Read blocks from a block device
     * @param dev Device to read from
     * @param buf Buffer to write data to
     * @param lba Logical Block Address (block number) to read from
     * @param count Number of blocks to read
     */
    int (*read)(struct block_dev* dev, void* buf, size_t lba, size_t count);

    /**
     * Write blocks to a block device
     * @param dev Device to write to
     * @param buf Buffer of data to write
     * @param lba Logical Block Address to write to
     * @param count Number of blocks to write
     */
    int (*write)(struct block_dev* dev, const void* buf, size_t lba, size_t count);
};

/**
 * Represents a block device
 */
struct block_dev {
    struct block_ops* ops; ///< Methods associated with this block device
    struct driver* driver; ///< Driver associated with this block device
    char* name; ///< FS-mountable name, e.g. hda1 or nvme0n1p2
    unsigned int id; ///< Driver-specific

    size_t block_size; ///< Size of each block in bytes
    size_t nblocks; ///< Total number of blocks
};

/**
 * Add a block device
 * @param dev Device structure to add
 * @return 0 on success, 1 on failure
 */
int add_blkdev(struct block_dev* dev);

/**
 * Get the default block device
 * TODO: replace this with VFS lookup
 * @return The default block device
 */
struct block_dev* default_blkdev();

#endif