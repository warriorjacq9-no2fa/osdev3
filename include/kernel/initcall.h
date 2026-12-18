#ifndef INITCALL_H
#define INITCALL_H

/**
 * @file initcall.h
 * @brief Init-call macros. Use these to flag a function to be called on boot.
 *
 * Example usage:
 * ```c
 * void _example_init();
 * static initcall_t example_init __initcall_0 = _example_init;
 * ```
 * Where _example_init is the function you want called on boot.
 * The macros are numbered by call order, with `__initcall_low` being the
 * first and` __initcall_3` the last.
 * Call order between two functions with the same macro is undefined.
 * Additionally, `__initcall_low` functions are called before paging is setup.
 * This means `__initcall_low` functions cannot use kmalloc()
 */

/**
 * The initcall function type
 */
typedef void (*initcall_t)(void);

#define __initcall_low __attribute((used, section(".initcall.low")))
#define __initcall_0 __attribute((used, section(".initcall.0")))
#define __initcall_1 __attribute((used, section(".initcall.1")))
#define __initcall_2 __attribute((used, section(".initcall.2")))
#define __initcall_3 __attribute((used, section(".initcall.3")))

#endif