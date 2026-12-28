#include <kernel/dllist.h>
#include <kernel/kmalloc.h>

struct doubly_linked_list* dllist_create() {
    struct doubly_linked_list* list = kmalloc(sizeof(struct doubly_linked_list), 0);
    if(list) {
        list->next = NULL;
        list->prev = NULL;
    }
    return list;
}

void dllist_append(struct doubly_linked_list* list, void* data) {
    struct doubly_linked_list* entry = kmalloc(sizeof(struct doubly_linked_list), 0);
    entry->data = data;
    entry->next = NULL;
    struct doubly_linked_list* ptr = list;
    while(ptr->next) {
        ptr = ptr->next;
    }
    entry->prev = ptr;
    ptr->next = entry;
}

struct doubly_linked_list* dllist_prepend(struct doubly_linked_list* list, void* data) {
    struct doubly_linked_list* entry = kmalloc(sizeof(struct doubly_linked_list), 0);
    entry->data = data;
    entry->prev = NULL;
    struct doubly_linked_list* ptr = list;
    while(ptr->prev) {
        ptr = ptr->prev;
    }
    entry->next = ptr;
    ptr->prev = entry;
    return entry;
}

void dllist_remove(struct doubly_linked_list* list, size_t idx, bool shouldFree) {
    size_t cur = 0;
    idx += 1; // Account for the root list element
    struct doubly_linked_list* ptr = list;
    while(cur < idx && ptr) {
        ptr = ptr->next;
        cur++;
    }

    ptr->prev->next = ptr->next;
    ptr->next->prev = ptr->prev;
    if(shouldFree) kfree(ptr->data);
    kfree(ptr);
}

void* dllist_get(struct doubly_linked_list* list, size_t idx) {
    size_t cur = 0;
    idx += 1; // Account for the root list element
    struct doubly_linked_list* ptr = list;
    while(cur < idx && ptr) {
        ptr = ptr->next;
        cur++;
    }
    if(ptr) return ptr->data;
    else return NULL;
}

size_t dllist_len(struct doubly_linked_list* list) {
    size_t len = 0;
    struct doubly_linked_list* cur = list->next;
    while(cur) {
        len++;
        cur = cur->next;
    }
    return len;
}