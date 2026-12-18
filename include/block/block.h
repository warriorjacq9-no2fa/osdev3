#ifndef BLOCK_H
#define BLOCK_H

#include <drivers/drivers.h>
#include <stddef.h>

/**
 * @file block.h
 * Block (storage) device abstraction layer
 */

typedef struct block_ops blkops_t;
typedef struct block_device blkdev_t;

struct block_ops {
    int (*read)(blkdev_t* dev, void* buf, size_t lba, size_t count);
    int (*write)(blkdev_t* dev, const void* buf, size_t lba, size_t count);
};

struct block_device {
    blkops_t* ops; ///< Methods associated with this block device
    driver_t* driver; ///< Driver associated with this block device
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
int add_blkdev(blkdev_t* dev);

/**
 * Get the default block device
 * TODO: replace this with VFS lookup
 * @return The default block device
 */
blkdev_t* default_blkdev();

#endif