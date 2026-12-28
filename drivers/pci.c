#include <drivers/pci.h>
#include <drivers/drivers.h>
#include <kernel/kmalloc.h>
#include <kernel/klog.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <io.h>

struct pci_class_lookup {
    uint8_t class_code;
    const char* name;
};

/* =========================
 * PCI subclass tables
 * ========================= */

static const struct pci_class_lookup pci_class_0[] = {
    {0x00, "Unclassified device"},
    {0x01, "VGA compatible"}
};

static const struct pci_class_lookup pci_class_1[] = {
    {0x00, "SCSI controller"},
    {0x01, "IDE controller"},
    {0x02, "Floppy disk controller"},
    {0x03, "IPI bus controller"},
    {0x04, "RAID controller"},
    {0x05, "ATA controller"},
    {0x06, "SATA controller"},
    {0x07, "SAS controller"},
    {0x08, "NVRAM controller"},
    {0x80, "Generic mass storage controller"}
};

static const struct pci_class_lookup pci_class_2[] = {
    {0x00, "Ethernet controller"},
    {0x01, "Token ring controller"},
    {0x02, "FDDI controller"},
    {0x03, "ATM controller"},
    {0x04, "ISDN controller"},
    {0x05, "WorldFip controller"},
    {0x06, "PICMG 2.14 controller"},
    {0x07, "Infiniband controller"},
    {0x08, "Fabric controller"},
    {0x80, "Generic network controller"}
};

static const struct pci_class_lookup pci_class_3[] = {
    {0x00, "VGA compatible controller"},
    {0x01, "XGA controller"},
    {0x02, "3D controller"},
    {0x80, "Generic display controller"}
};

static const struct pci_class_lookup pci_class_4[] = {
    {0x00, "Video controller"},
    {0x01, "Audio controller"},
    {0x02, "Computer telephony device"},
    {0x03, "Audio device"},
    {0x80, "Generic multimedia controller"}
};

static const struct pci_class_lookup pci_class_5[] = {
    {0x00, "RAM controller"},
    {0x01, "Flash controller"},
    {0x80, "Generic memory controller"}
};

static const struct pci_class_lookup pci_class_6[] = {
    {0x00, "Host bridge"},
    {0x01, "ISA bridge"},
    {0x02, "EISA bridge"},
    {0x03, "MCA bridge"},
    {0x04, "PCI to PCI bridge"},
    {0x05, "PCMCIA bridge"},
    {0x06, "NuBus bridge"},
    {0x07, "CardBus bridge"},
    {0x08, "RACEway bridge"},
    {0x09, "PCI to PCI bridge"},
    {0x0A, "Infiniband to PCI host bridge"},
    {0x80, "Generic bridge"}
};

static const struct pci_class_lookup pci_class_7[] = {
    {0x00, "Serial controller"},
    {0x01, "Parallel controller"},
    {0x02, "Multiport serial controller"},
    {0x03, "Modem"},
    {0x04, "IEEE 488.1/2 controller"},
    {0x05, "Smart Card controller"},
    {0x80, "Generic communication controller"}
};

static const struct pci_class_lookup pci_class_8[] = {
    {0x00, "Programmable interrupt controller"},
    {0x01, "DMA controller"},
    {0x02, "System timer"},
    {0x03, "Real-time clock controller"},
    {0x04, "PCI Hotplug controller"},
    {0x05, "SD host controller"},
    {0x06, "IOMMU"},
    {0x80, "Generic base system peripheral"}
};

static const struct pci_class_lookup pci_class_9[] = {
    {0x00, "Keyboard controller"},
    {0x01, "Digitizer pen"},
    {0x02, "Mouse controller"},
    {0x03, "Scanner controller"},
    {0x04, "Gameport controller"},
    {0x80, "Generic input device controller"}
};

static const struct pci_class_lookup pci_class_10[] = {
    {0x00, "Docking station"},
    {0x80, "Generic docking station"}
};

static const struct pci_class_lookup pci_class_11[] = {
    {0x00, "Intel 386 processor"},
    {0x01, "Intel 486 processor"},
    {0x02, "Intel Pentium processor"},
    {0x03, "Intel Pentium Pro processor"},
    {0x10, "DEC Alpha processor"},
    {0x20, "IBM PowerPC processor"},
    {0x30, "MIPS processor"},
    {0x40, "Co-processor"},
    {0x80, "Generic processor"}
};

static const struct pci_class_lookup pci_class_12[] = {
    {0x00, "FireWire controller"},
    {0x01, "ACCESS bus controller"},
    {0x02, "SSA controller"},
    {0x03, "USB controller"},
    {0x04, "Fibre channel"},
    {0x05, "SMBus controller"},
    {0x06, "InfiniBand controller"},
    {0x07, "IPMI interface"},
    {0x08, "SERCOS interface"},
    {0x09, "CANBus controller"},
    {0x80, "Generic serial bus controller"}
};

static const struct pci_class_lookup pci_class_13[] = {
    {0x00, "iRDA compatible controller"},
    {0x01, "Consumer IR controller"},
    {0x10, "RF controller"},
    {0x11, "Bluetooth controller"},
    {0x12, "Broadband controller"},
    {0x20, "802.1a Ethernet controller"},
    {0x21, "802.1b Ethernet controller"},
    {0x80, "Generic wireless controller"}
};

static const struct pci_class_lookup pci_class_14[] = {
    {0x00, "I20 controller"}
};

static const struct pci_class_lookup pci_class_15[] = {
    {0x01, "Satellite TV controller"},
    {0x02, "Satellite audio controller"},
    {0x03, "Satellite voice controller"},
    {0x04, "Satellite data controller"}
};

static const struct pci_class_lookup pci_class_16[] = {
    {0x00, "Network/Computing encryption controller"},
    {0x10, "Entertainment encryption controller"},
    {0x80, "Generic encryption controller"}
};

static const struct pci_class_lookup pci_class_17[] = {
    {0x00, "DPIO module"},
    {0x01, "Performance counter"},
    {0x10, "Communication synchronizer"},
    {0x20, "Signal processing manager"},
    {0x80, "Generic signal processing controller"}
};

/* =========================
 * Pointer table
 * ========================= */

static const struct pci_class_lookup* pci_classes[] = {
    pci_class_0,
    pci_class_1,
    pci_class_2,
    pci_class_3,
    pci_class_4,
    pci_class_5,
    pci_class_6,
    pci_class_7,
    pci_class_8,
    pci_class_9,
    pci_class_10,
    pci_class_11,
    pci_class_12,
    pci_class_13,
    pci_class_14,
    pci_class_15,
    pci_class_16,
    pci_class_17
};

/* =========================
 * Length table
 * ========================= */

static const size_t pci_class_lengths[] = {
    sizeof(pci_class_0) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_1) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_2) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_3) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_4) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_5) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_6) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_7) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_8) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_9) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_10) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_11) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_12) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_13) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_14) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_15) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_16) / sizeof(struct pci_class_lookup),
    sizeof(pci_class_17) / sizeof(struct pci_class_lookup)
};

uint32_t pci_read_word(uint8_t bus, uint8_t dev, uint8_t func, uint8_t off) {
    union pci_config_address address = {
        .cfg = {
            .en = 1,
            .bus = bus,
            .dev = dev,
            .func = func,
            .off = off & 0xFC
        }
    };

    outl(PCI_CONFIG_ADDR, address.val);
    return inl(PCI_CONFIG_DATA);
}

uint16_t pci_read_short(uint8_t bus, uint8_t dev, uint8_t func, uint8_t off) {
    uint32_t word = pci_read_word(bus, dev, func, off);
    size_t shift = off & 2;
    return (uint16_t)((word >> (shift * 8)) & 0xFFFF);
}

uint8_t pci_read_byte(uint8_t bus, uint8_t dev, uint8_t func, uint8_t off) {
    uint32_t word = pci_read_word(bus, dev, func, off);
    size_t shift = off & 3;
    return (uint8_t)((word >> (shift * 8)) & 0xFF);
}

uint16_t pci_get_vendor(uint8_t bus, uint8_t dev, uint8_t func) {
    return pci_read_short(bus, dev, func, offsetof(struct pci_header_common, vid));
}

uint32_t* pci_get_bars(uint8_t bus, uint8_t dev, uint8_t func) {
    if(pci_get_vendor(bus, dev, func) == 0xFFFF) return NULL;
    uint8_t header_type = pci_read_byte(bus, dev, func, offsetof(struct pci_header_common, header_type));
    size_t limit;
    switch(header_type & 0x7F) {
        case 0: limit = 6; break;
        case 1: limit = 2; break;
        default: return NULL;
    }
    uint32_t* bars = kmalloc(6 * sizeof(uint32_t), 0);
    for(size_t i = 0; i < limit; i++) {
        uint32_t bar = pci_read_word(bus, dev, func, sizeof(struct pci_header_common) + (i * sizeof(uint32_t)));
        bars[i] = bar;
    }
    return bars;
}

void* pci_get_data(uint8_t bus, uint8_t dev, uint8_t func) {
    if(pci_get_vendor(bus, dev, func) == 0xFFFF) return NULL;
    uint32_t data[sizeof(struct pci_header_common) / sizeof(uint32_t)];
    for(size_t i = 0; i < sizeof(struct pci_header_common); i += sizeof(uint32_t)) {
        data[i / sizeof(uint32_t)] = pci_read_word(bus, dev, func, i);
    }
    struct pci_header_common* hc = (struct pci_header_common*)data;
    void* ret = NULL;
    switch(hc->header_type & 0x7F) {
        case 0:
            ret = kmalloc(sizeof(struct pci_header_common) + sizeof(struct pci_header_0), 0);
            memcpy(ret, hc, sizeof(struct pci_header_common));
            uint32_t* buf = (uint32_t*)((uint8_t*)ret + sizeof(struct pci_header_common));
            for(size_t i = 0; i < sizeof(struct pci_header_0); i += sizeof(uint32_t)) {
                buf[i / sizeof(uint32_t)] = pci_read_word(bus, dev, func, sizeof(struct pci_header_common) + i);
            }
            break;

        case 1:
            ret = kmalloc(sizeof(struct pci_header_common) + sizeof(struct pci_header_1), 0);
            memcpy(ret, hc, sizeof(struct pci_header_common));
            buf = (uint32_t*)((uint8_t*)ret + sizeof(struct pci_header_common));
            for(size_t i = 0; i < sizeof(struct pci_header_1); i += sizeof(uint32_t)) {
                buf[i / sizeof(uint32_t)] = pci_read_word(bus, dev, func, sizeof(struct pci_header_common) + i);
            }
            break;
    }
    return ret;
}

const char* pci_get_classname(uint8_t class_code, uint8_t subclass)
{
    if (class_code >= 18)
        return "Unknown class";

    for (size_t i = 0; i < pci_class_lengths[class_code]; i++) {
        if (pci_classes[class_code][i].class_code == subclass)
            return pci_classes[class_code][i].name;
    }

    return "Unknown subclass";
}

void pci_check_function(uint8_t bus, uint8_t dev, uint8_t func) {
    void* data = pci_get_data(bus, dev, func);
    struct pci_header_common* hdr = (struct pci_header_common*)data;
    puts("\r\n");
    kprintf(LOG_INFO, "pci", "%02x %02x.%02x:%x (%02x) %s %04x:%04x\r\n",
        hdr->header_type,
        bus, dev, func,
        hdr->prog_if,
        pci_get_classname(hdr->class_code, hdr->subclass),
        hdr->vid,
        hdr->did
    );
    switch(hdr->header_type & 0x7F) {
        case 0:
            uint32_t* bars = pci_get_bars(bus, dev, func);
            if(bars == NULL) return;
            struct pci_device* device = kmalloc(sizeof(struct pci_device), 0);
            memcpy(device->bar, bars, 6 * sizeof(uint32_t));
            
            for(int i = 0; i < 6; i++) {
                uint32_t bar = device->bar[i];
                switch(bar & 0x01) {
                    case 0:
                        device->mmio[i] = true;
                        switch(bar & 0x06) {
                            case 0:
                                device->bar[i] = bar & 0xFFFFFFF0;
                                break;
                            case 1:
                                device->bar[i] = bar & 0xFFF0;
                                break;
                            case 2:
                                //device->bar[i] = bar & 0xFFFFFFF0;
                                //device->bar[i] |= ((uint64_t)bars[++i] & 0xFFFFFFFF) << 32;
                                break;
                        }
                        break;
                    case 1:
                        device->mmio[i] = false;
                        device->bar[i] = bar & 0xFFFFFFFC;
                        break;
                }
            }

            device->prog_if = hdr->prog_if;
            device->device.id.bus_type = BUS_TYPE_PCI;
            device->device.id.pci = (struct pci_devid){
                .vid = hdr->vid,
                .did = hdr->did,
                .class_code = hdr->class_code,
                .subclass = hdr->subclass
            };
            device_publish((struct device*)device);
            break;
        
        case 1:
            struct pci_header_1* h1 = (struct pci_header_1*)((uint8_t*)data + sizeof(struct pci_header_common));
            kprintf(LOG_INFO, "pci", "Bridge %02x->%02x (sub %02x)\r\n",
                h1->prim_bus, h1->sec_bus, h1->subordinate_bus
            );
            break;
    }
}

void pci_enumerate() {
    for(int bus = 0; bus < 256; bus++) {
        for(int dev = 0; dev < 32; dev++) {
            uint16_t vendor = pci_get_vendor(bus, dev, 0);
            if(vendor == 0xFFFF) continue;
            pci_check_function(bus, dev, 0);
            uint8_t htype = pci_read_byte(bus, dev, 0, offsetof(struct pci_header_common, header_type));
            if(htype & 0x80) {
                for(int func = 1; func < 8; func++) {
                    vendor = pci_get_vendor(bus, dev, func);
                    if(vendor != 0xFFFF) {
                        pci_check_function(bus, dev, func);
                    }
                }
            }
        }
    }
}