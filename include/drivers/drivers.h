#ifndef DRIVER_H
#define DRIVER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

enum bus_type {
    BUS_TYPE_PCI = 1,
    BUS_TYPE_COUNT
};

struct pci_devid {
    uint16_t vid;
    uint16_t did;
    uint16_t class_code;
    uint16_t subclass;
};

struct acpi_devid {
    char hid[9];
    char uid[9];
};

struct eisa_devid {
    char eisa_id[8];
};

struct devid {
    enum bus_type bus_type;
    union {
        struct pci_devid pci;
        struct acpi_devid acpi;
        struct eisa_devid eisa;
    };
};

#define DEVICE_ID_TABLE_END  { .bus_type = BUS_TYPE_COUNT }

struct device {
    struct devid id;
    struct driver* driver;
};

enum probe_result {
    PROBE_OK = 0,       /* driver claimed the device         */
    PROBE_SKIP = 1,     /* driver doesn't want this device   */
    PROBE_ERROR = -1,   /* hard error during probe           */
};

struct driver {
    const char* name;
    struct devid* id_table;

    enum probe_result (*probe)(struct device* dev);
    void (*remove)(struct device* dev);
};

void driver_register(struct driver* drv);
void driver_unregister(struct driver* drv);
void device_publish(struct device* dev);
void device_unpublish(struct device* dev);

#endif