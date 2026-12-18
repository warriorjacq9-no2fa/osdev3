#ifndef KTHREAD_H
#define KTHREAD_H

#include <stdint.h>
#include <stddef.h>

/**
 * @file kthread.h
 * Kernel thread framework for kernel-mode and usermode threads
 */

#define THREAD_STACK_SIZE (16 * 1024) // 16 KiB stacks
#define PRIV_KERNEL 0
#define PRIV_USER   3

typedef void*(*kthread_t)(void*);

enum ktask_state {
    TS_UNUSED,
    TS_RUNNING,
    TS_DONE
};

typedef struct kt_context {
    kthread_t thread;
    volatile unsigned char state;
    void* arg;
    void* res;

    void* stack_base;
    void* kstack_base;
    uintptr_t sp, ksp;
} kt_context_t;

/**
 * Call within a kernel thread to exit
 * @param res Result of the thread
 */
void kthread_ret(void* res);

/**
 * Create a thread
 * @param fd Set to a descriptor number representing the created thread
 * @param thread Function to call in the thread
 * @param arg Argument to pass to the function
 * @param priv Priviledge level of the thread. PRIV_KERNEL for kernel threads, PRIV_USER for user threads
 */
int kthread_create(size_t *fd, kthread_t thread, void* arg, char priv);

/**
 * Schedule and switch to the next thread
 * Called by arch/x86/kthread.S
 */
void kthread_schedule(uintptr_t **curr_sp, uintptr_t **next_sp);

/**
 * Wait on a thread to exit. This function busy-waits until that thread exits
 * @param fd Descriptor of thread to wait on
 */
void* kthread_join(size_t fd);

#endif