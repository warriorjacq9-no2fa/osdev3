#include <kernel/kmalloc.h>
#include <kernel/klog.h>
#include <kernel/initcall.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define MAX_COALESCE 65536
#define MIN_SPLIT (sizeof(struct kheap_header) + 8 + sizeof(struct kheap_footer))

void _kheap_init();
static initcall_t kheap_init __initcall_low = _kheap_init;

struct kheap_header {
    size_t size;
    char flags;
};

struct kheap_footer {
    struct kheap_header* header;
};

extern size_t __kheap_start;

static void* heap_ptr[2];
static void* heap_base[2];

void _kheap_init() {
    heap_base[0] = (void*)(((size_t)&__kheap_start + 0xFFF) & 0xFFFFF000);
    heap_ptr[0] = heap_base[0];
    heap_base[1] = (void*)(0x10000000);
    heap_ptr[1] = heap_base[1];
    kprintf(LOG_INFO, "kmalloc", "Heap at %p (%p)\r\n", heap_ptr[0], &__kheap_start);
}

void* kmalloc(size_t size, char flags) {
    if(size == 0) {
#ifdef KMALLOC_DEBUG
            kprintf(LOG_WARN, "kmalloc", "Size is 0\r\n");
#endif
        return NULL;
    }
    size_t heap_idx = (flags & MEM_USER) ? 1 : 0;
    size_t a_size = (size + 0x7) & ~0x7;
    void* c = heap_base[heap_idx];
    while(c < heap_ptr[heap_idx]) {
        struct kheap_header* hdr = (struct kheap_header*)c;
        void* addr = (void*)((char*)c + sizeof(struct kheap_header));
        void* next = (void*)((char*)addr + hdr->size + sizeof(struct kheap_footer));
        if(!(hdr->flags & MEM_PRESENT) && hdr->size >= a_size) {
            hdr->flags = MEM_PRESENT;
            hdr->flags |= flags;
#ifdef KMALLOC_DEBUG
            kprintf(LOG_INFO, "kmalloc", "Found free block at %p with size %u, for size %u\r\n", addr, hdr->size, size);
#endif
            if((hdr->size - a_size) >= MIN_SPLIT) {
                struct kheap_footer *new_ftr = (struct kheap_footer*)((char*)addr + a_size);
                new_ftr->header = hdr;
                struct kheap_header *new_hdr = (struct kheap_header*)((char*)new_ftr + sizeof(struct kheap_footer));
                new_hdr->size = (hdr->size - a_size) - sizeof(struct kheap_header) - sizeof(struct kheap_footer);
                new_hdr->flags &= ~MEM_PRESENT;
                struct kheap_footer *old_ftr = (struct kheap_footer*)((char*)addr + hdr->size);
                old_ftr->header = new_hdr;
                hdr->size = a_size;
#ifdef KMALLOC_DEBUG
                kprintf(LOG_INFO, "kmalloc", "Split into new block at %p of size %u\r\n",
                    (char*)new_hdr + sizeof(struct kheap_header), new_hdr->size
                );
#endif
            }
            return addr;
        }
        c = next;
    }
    struct kheap_header *hdr = (struct kheap_header*)heap_ptr[heap_idx];
    hdr->flags = MEM_PRESENT;
    hdr->flags |= flags;
    hdr->size = a_size;
    heap_ptr[heap_idx] += sizeof(struct kheap_header);

    void* addr = heap_ptr[heap_idx];
    heap_ptr[heap_idx] += a_size;

    struct kheap_footer *ftr = (struct kheap_footer*)heap_ptr[heap_idx];
    ftr->header = hdr;
    heap_ptr[heap_idx] += sizeof(struct kheap_footer);
#ifdef KMALLOC_DEBUG
    kprintf(LOG_INFO, "kmalloc", "Created block at %p with size %u\r\n", addr, a_size);
#endif
    return addr;
}

int __kmem_is_user(void* addr) {
    if(addr == NULL) return 0;

    return (addr <= (void*)0xC0000000) && (addr >= (void*)0x10000000);
}

void kfree(void* addr) {
    if(addr == NULL) return;
    // HDR is the address of the start of this block
    struct kheap_header *hdr = (struct kheap_header*)((char*)addr - sizeof(struct kheap_header));
    if(!(hdr->flags & MEM_PRESENT)) return;
    size_t heap_idx = (hdr->flags & MEM_USER) ? 1 : 0;
    struct kheap_footer *ftr = (struct kheap_footer*)((char*)addr + hdr->size);
    hdr->flags &= ~MEM_PRESENT;
#ifdef KMALLOC_DEBUG
    size_t o_size = hdr->size;
#endif

    // Coalesce neighbors
    struct kheap_header *right = (struct kheap_header*)((char*)ftr + sizeof(struct kheap_footer));

    if((void*)right < heap_ptr[heap_idx] && !(right->flags & MEM_PRESENT) && right->size <= MAX_COALESCE) {
        struct kheap_footer *ftr_right = (struct kheap_footer*)(
            (char*)right + sizeof(struct kheap_header) + right->size
        );
        hdr->size += sizeof(struct kheap_footer) + sizeof(struct kheap_header) + right->size;
        ftr = ftr_right;
        ftr->header = hdr;
#ifdef KMALLOC_DEBUG
        kprintf(LOG_INFO, "kmalloc", "Coalesced block on right of size %u\r\n", right->size, addr);
#endif
    }
    
    if((void*)hdr > heap_base[heap_idx]) {
        struct kheap_footer *ftr_left = (struct kheap_footer*)((char*)hdr - sizeof(struct kheap_footer));
        struct kheap_header *left = ftr_left->header;
        if(!(left->flags & MEM_PRESENT) && left->size <= MAX_COALESCE) {
    #ifdef KMALLOC_DEBUG
            kprintf(LOG_INFO, "kmalloc", "Coalesced block on left of size %u\r\n", left->size, addr);
    #endif
            left->size += sizeof(struct kheap_footer) + sizeof(struct kheap_header) + hdr->size;
            hdr = left;
            ftr->header = left;
        }
    }

#ifdef KMALLOC_DEBUG
    if(ftr->header != hdr) {
        kprintf(LOG_WARN, "kmalloc", "Footer points to %p, expected %p\r\n", ftr->header, hdr);
    }
#endif

#ifdef KMALLOC_DEBUG
    kprintf(LOG_INFO, "kmalloc", "Freed block of size %u, total size %u at %p\r\n", o_size, hdr->size, addr);
#endif
}