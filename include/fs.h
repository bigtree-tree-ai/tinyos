/**
 * fs.h - 虚拟文件系统声明
 *
 * 实现一个简单的内存文件系统（RAMFS）
 * 支持目录和文件的基本操作
 */

#ifndef FS_H
#define FS_H

#include "types.h"

/* 文件系统常量 */
#define FS_MAX_FILES        64      /* 最大文件数 */
#define FS_MAX_DIRS         16      /* 最大目录数 */
#define FS_MAX_PATH         128     /* 最大路径长度 */
#define FS_MAX_NAME         32      /* 最大文件名长度 */
#define FS_MAX_FILE_SIZE    4096    /* 最大文件大小 */

/* 文件类型 */
typedef enum {
    FS_TYPE_FILE = 1,       /* 普通文件 */
    FS_TYPE_DIR  = 2        /* 目录 */
} fs_type;

/**
 * 文件结构
 */
typedef struct fs_file {
    char name[FS_MAX_NAME];         /* 文件名 */
    fs_type type;                   /* 文件类型 */
    uint32_t size;                  /* 文件大小 */
    char data[FS_MAX_FILE_SIZE];    /* 文件内容 */
    int in_use;                     /* 是否在使用 */
} fs_file;

/**
 * 目录结构
 */
typedef struct fs_dir {
    char name[FS_MAX_NAME];         /* 目录名 */
    char path[FS_MAX_PATH];         /* 完整路径 */
    int parent_index;               /* 父目录索引 (-1 表示根目录) */
    int in_use;                     /* 是否在使用 */
} fs_dir;

/**
 * 目录项结构（用于 ls 命令输出）
 */
typedef struct {
    char name[FS_MAX_NAME];
    fs_type type;
    uint32_t size;
} fs_dirent;

/**
 * 初始化文件系统
 * 创建根目录和基本目录结构
 */
void fs_init(void);

/**
 * 获取当前工作目录
 * @return 当前工作目录路径
 */
const char* fs_getcwd(void);

/**
 * 切换目录
 * @param path 目标路径
 * @return 0 成功, -1 失败
 */
int fs_chdir(const char* path);

/**
 * 创建目录
 * @param name 目录名
 * @return 0 成功, -1 失败
 */
int fs_mkdir(const char* name);

/**
 * 创建文件
 * @param name 文件名
 * @return 文件索引, -1 失败
 */
int fs_create(const char* name);

/**
 * 删除文件
 * @param name 文件名
 * @return 0 成功, -1 失败
 */
int fs_remove(const char* name);

/**
 * 写入文件
 * @param name 文件名
 * @param data 数据
 * @param size 数据大小
 * @return 写入的字节数, -1 失败
 */
int fs_write(const char* name, const char* data, uint32_t size);

/**
 * 读取文件
 * @param name 文件名
 * @param buffer 缓冲区
 * @param size 缓冲区大小
 * @return 读取的字节数, -1 失败
 */
int fs_read(const char* name, char* buffer, uint32_t size);

/**
 * 获取文件信息
 * @param name 文件名
 * @param dirent 输出目录项信息
 * @return 0 成功, -1 失败
 */
int fs_stat(const char* name, fs_dirent* dirent);

/**
 * 列出目录内容
 * @param path 目录路径 (NULL 表示当前目录)
 * @param entries 输出目录项数组
 * @param max_entries 最大条目数
 * @return 实际条目数
 */
int fs_listdir(const char* path, fs_dirent* entries, int max_entries);

/**
 * 检查文件是否存在
 * @param name 文件名
 * @return 1 存在, 0 不存在
 */
int fs_exists(const char* name);

#endif /* FS_H */
