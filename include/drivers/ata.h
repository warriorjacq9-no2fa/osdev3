#ifndef D_ATA_H
#define D_ATA_H

#include <block/block.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define ATA_DATA    0
#define ATA_ERR     1
#define ATA_FEAT    1
#define ATA_SECS    2
#define ATA_LBALOW  3
#define ATA_LBAMID  4
#define ATA_LBAHIGH 5
#define ATA_DRIVE   6
#define ATA_STATUS  7
#define ATA_CMD     7

/**
 * An ATA disk slot
 */
struct ata_disk {
    bool present; ///< Whether a drive is present in this slot
    char* name; ///< Name of the drive, if it is present
    uint64_t size; ///< Drive capacity, in bytes

    bool lba48; ///< Whether the drive can use 48-bit LBA addressing
    bool dma; ///< Whether the drive supports DMA transfer
};

/**
 * An ATA controller
 */
struct ata_controller {
    uint16_t base[2]; ///< The I/O base addresses for the channels in this controller
    uint16_t ctrl[2]; ///< The I/O base addresses for the channel control ports in this controller
    
    struct ata_disk disks[4]; ///< Array of disks associated with this controller
};

#endif