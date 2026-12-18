#ifndef KCALL_H
#define KCALL_H

#include <stdint.h>
#include <stddef.h>

/**
 * @file kcall.h
 * @brief The kernel userspace interface.
 *
 * The kcall ABI is as follows:
 * | Register | Value |
 * | --- | --- |
 * | EAX | kcall ID, one of the macros in this file |
 * | EBX | A1 (Parameter 1), specific to each kcall |
 * | ECX | A2 |
 * | EDX | A3 |
 * | EDI | A4 |
 */

#define KCALL_EXIT  1
#define KCALL_PRINT 2

/**
 * The kcall userspace function.
 * Call in userspace to make a system call.
 * List of kcalls:
 * | ID | Description | A1 | A2 | A3 | A4 |
 * | --- | --- | --- | --- | --- | --- |
 * | 1 | KCALL_EXIT, exits the current process | Pointer to result of thread | Length of A1 | None | None |
 * | 2 | KCALL_PRINT, prints a string | String to print | Length of string, including null terminator | None | None |
 * Defined in {@link usr/arch/x86/kcall.S}
 */
void kcall(
    size_t id,
    uintptr_t a1, uintptr_t a2, uintptr_t a3, uintptr_t a4
);

/**
 * Process a kcall.
 * Called by exception_handler()
 */
void kcall_proc(
    size_t id,
    uintptr_t a1, uintptr_t a2, uintptr_t a3, uintptr_t a4
);

#endif