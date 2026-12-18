#ifndef VFS_H
#define VFS_H

#include <stddef.h>
#include <stddef_.h>
#include <stdint.h>

/**
 * @file vfs.h
 * @brief Virtual File System abstraction layer
 */

#define EFAIL       1
#define ENOENT      2
#define E2BIG       3
#define EMEM        4
#define EEXIST      5
#define EISDIR      6

#define O_RDONLY    0x0001
#define O_WRONLY    0x0002
#define O_RDWR      0x0003

#define O_CLOEXEC   0x0004
#define O_CREAT     0x0008
#define O_DIRECTORY 0x0010
#define O_EXCL      0x0020
#define O_NOFOLLOW  0x0040
#define O_TMPFILE   0x0080
#define O_TRUNC     0x0100
#define O_APPEND    0x0200

#define S_IRUSR     0x0100
#define S_IWUSR     0x0080
#define S_IXUSR     0x0040
#define S_IRWXU     (S_IRUSR | S_IWUSR | S_IXUSR)

#define S_IRGRP     0x0020
#define S_IWGRP     0x0010
#define S_IXGRP     0x0008
#define S_IRWXG     (S_IRGRP | S_IWGRP | S_IXGRP)

#define S_IROTH     0x0004
#define S_IWOTH     0x0002
#define S_IXOTH     0x0001
#define S_IRWXO     (S_IROTH | S_IWOTH | S_IXOTH)

#define S_ISSOCK(n) (n & 0xC000)
#define S_ISLNK(n)  (n & 0xA000)
#define S_ISREG(n)  (n & 0x8000)
#define S_ISBLK(n)  (n & 0x6000)
#define S_ISDIR(n)  (n & 0x4000)
#define S_ISCHR(n)  (n & 0x2000)
#define S_ISFIFO(n) (n & 0x1000)


typedef struct vnode vnode_t;
typedef struct stat stat_t;
typedef struct vnode_ops vops_t;

/**
 * Collection of driver-implemented functions
 */
struct vnode_ops {
    /**
     * Open a file
     * @param node vnode to initialize
     * @param filename Absolute filepath to open
     * @param flags Flags to use when opening file
     * @param ... Creation mode to use if using O_CREAT or O_TMPFILE
     * @return 0 on success, <0 on failure
    */
    int (*open)(vnode_t* node, const char* filename, int flags, ...);
    /**
     * Close a file
     * @param node vnode to close
     * @return 0 on success, <0 on failure
     */
    int (*close)(vnode_t* node);
    
    /**
     * Read data from a file
     * @param node vnode to read
     * @param buf Buffer to write data into
     * @param off Offset to start reading from in bytes
     * @param len Length to read in bytes
     * @return length read on success, <0 on failure
     */
    ssize_t (*read)(vnode_t* node, void* buf, size_t off, size_t len);
    
    /**
     * Write data to a file
     * @param node vnode to write
     * @param buf Buffer of data to write
     * @param off Offset to start writing to in bytes
     * @param len Length to write in bytes
     * @return Length written on success, <0 on failure
     */
    ssize_t (*write)(vnode_t* node, void* buf, size_t off, size_t len);
    
    /**
     * Fetch info of a file without opening it
     * @param filename Absolute filepath to stat
     * @param buf Buffer to write data into, should be {@code sizeof(stat_t)} bytes long
     */
    int (*stat)(const char* filename, stat_t* buf);
    
    /**
     * Fetch info of an opened file
     * @param node vnode to stat
     * @param buf Buffer to write data into, should be {@code sizeof(stat_t)} bytes long
     */
    int (*fstat)(vnode_t* node, stat_t* buf);
};

/**
 * Represents a file
 */
struct vnode {
    vops_t *ops; ///< Methods associated with this vnode
    int flags; ///< Flags that were passed to open
    int mode; ///< Mode (permissions) of the file
    void* private; ///< Private data, filesystem-specific
};

/**
 * Represents the info returned by a vnode_ops::stat or vnode_ops::fstat call
 */
struct stat {
    size_t st_ino; ///< Inode of file
    int st_mode; ///< Mode (permissions) of file
    size_t st_nlink; ///< Number of links associated with file
    uint32_t st_uid, st_gid; ///< User ID and Group ID that owns file
    size_t st_size; ///< Size of file, bytes
    size_t st_blksize; ///< Block size of filesystem
    size_t st_blocks; ///< Number of blocks the file owns
    int32_t st_atime, st_mtime, st_ctime; ///< Access, modify, and create times for file
};

#endif