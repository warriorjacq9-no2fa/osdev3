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

struct ata_disk {
    bool        present;
    char*       name;
    uint64_t    size;

    bool        lba48;
    bool        dma;
};

struct ata_controller {
    uint16_t    base[2];
    uint16_t    ctrl[2];
    uint16_t    base_bus;
    
    struct ata_disk  disks[4];
};

int ata_read(struct block_dev* dev, void* buf, size_t lba, size_t count);
int ata_write(struct block_dev* dev, const void* buf, size_t lba, size_t count);

#endif