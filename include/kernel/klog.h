#ifndef KLOG_H
#define KLOG_H

/**
 * @file klog.h
 * @brief Kernel logging framework
 */

/**
 * Possible logging levels
 */
enum klog_level {
    LOG_INFO,
    LOG_WARN,
    LOG_ERR
};

/**
 * Log a string
 * @param level Level at which to log
 * @param namespace Name to associate the log with
 * @param s String to log
 */
void klog(enum klog_level level, const char* namespace, const char* s);

/**
 * Log a string, with printf formatting
 * @param level Level at which to log
 * @param namespace Name to associate the log with
 * @param fmt Format
 * @param ... Values for the format
 */
void kprintf(enum klog_level level, const char* namespace, const char* fmt, ...);

#endif