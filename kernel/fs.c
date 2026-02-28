/**
 * fs.c - 虚拟文件系统实现
 *
 * 实现一个简单的内存文件系统（RAMFS）
 * 所有文件和目录都存储在内存中
 */

#include "fs.h"
#include "string.h"
#include "vga.h"

/* 文件表 */
static fs_file file_table[FS_MAX_FILES];

/* 目录表 */
static fs_dir dir_table[FS_MAX_DIRS];

/* 当前工作目录索引 */
static int current_dir = 0;

/* 当前工作目录路径 */
static char current_path[FS_MAX_PATH] = "/";

/**
 * 查找空闲文件槽
 */
static int find_free_file_slot(void) {
    for (int i = 0; i < FS_MAX_FILES; i++) {
        if (!file_table[i].in_use) {
            return i;
        }
    }
    return -1;
}

/**
 * 查找空闲目录槽
 */
static int find_free_dir_slot(void) {
    for (int i = 0; i < FS_MAX_DIRS; i++) {
        if (!dir_table[i].in_use) {
            return i;
        }
    }
    return -1;
}

/**
 * 查找目录
 */
static int find_dir(const char* name) {
    for (int i = 0; i < FS_MAX_DIRS; i++) {
        if (dir_table[i].in_use) {
            /* 检查完整路径匹配 */
            if (strcmp(dir_table[i].path, name) == 0) {
                return i;
            }
            /* 检查相对路径（在当前目录下） */
            if (dir_table[i].parent_index == current_dir) {
                if (strcmp(dir_table[i].name, name) == 0) {
                    return i;
                }
            }
        }
    }
    return -1;
}

/**
 * 查找文件
 */
static int find_file(const char* name) {
    for (int i = 0; i < FS_MAX_FILES; i++) {
        if (file_table[i].in_use) {
            /* 检查完整路径匹配 */
            char full_path[FS_MAX_PATH];
            strcpy(full_path, current_path);
            if (current_path[strlen(current_path) - 1] != '/') {
                strcat(full_path, "/");
            }
            strcat(full_path, name);

            if (strcmp(file_table[i].name, name) == 0) {
                /* 检查文件是否在当前目录 */
                return i;
            }
        }
    }
    return -1;
}

/**
 * 构建完整路径
 */
static void build_full_path(const char* name, char* full_path) {
    strcpy(full_path, current_path);
    if (current_path[strlen(current_path) - 1] != '/') {
        strcat(full_path, "/");
    }
    strcat(full_path, name);
}

/**
 * 初始化文件系统
 * 创建根目录和基本目录结构
 */
void fs_init(void) {
    /* 清空文件表 */
    memset(file_table, 0, sizeof(file_table));
    memset(dir_table, 0, sizeof(dir_table));

    /* 创建根目录 */
    dir_table[0].in_use = 1;
    strcpy(dir_table[0].name, "/");
    strcpy(dir_table[0].path, "/");
    dir_table[0].parent_index = -1;

    current_dir = 0;
    strcpy(current_path, "/");

    /* 创建一些默认目录 */
    fs_mkdir("home");
    fs_mkdir("bin");
    fs_mkdir("etc");
    fs_mkdir("tmp");

    /* 创建一些默认文件 */
    int f;

    /* /etc/motd - 登录欢迎消息 */
    f = fs_create("motd");
    if (f >= 0) {
        fs_write("motd", "Welcome to TinyOS!\nThis is a simple operating system.\nType 'help' for available commands.\n", 0);
    }

    /* /etc/version - 版本信息 */
    f = fs_create("version");
    if (f >= 0) {
        fs_write("version", "TinyOS v1.0\nBuild: 2026-02-28\n", 0);
    }

    /* /readme.txt */
    f = fs_create("readme.txt");
    if (f >= 0) {
        fs_write("readme.txt", "TinyOS - A Simple x86 Operating System\n\nFeatures:\n- VGA text mode display\n- Keyboard input\n- Virtual file system\n- Basic shell commands\n\nEnjoy!\n", 0);
    }
}

/**
 * 获取当前工作目录
 */
const char* fs_getcwd(void) {
    return current_path;
}

/**
 * 切换目录
 */
int fs_chdir(const char* path) {
    if (path == NULL || strlen(path) == 0) {
        return -1;
    }

    /* 处理根目录 */
    if (strcmp(path, "/") == 0) {
        current_dir = 0;
        strcpy(current_path, "/");
        return 0;
    }

    /* 处理 .. (上级目录) */
    if (strcmp(path, "..") == 0) {
        if (current_dir == 0) {
            /* 已经在根目录 */
            return 0;
        }
        /* 切换到父目录 */
        int parent = dir_table[current_dir].parent_index;
        if (parent >= 0) {
            current_dir = parent;
            strcpy(current_path, dir_table[parent].path);
        } else {
            current_dir = 0;
            strcpy(current_path, "/");
        }
        return 0;
    }

    /* 处理 . (当前目录) */
    if (strcmp(path, ".") == 0) {
        return 0;
    }

    /* 查找目录 */
    int dir_index = find_dir(path);
    if (dir_index < 0) {
        return -1;
    }

    current_dir = dir_index;
    strcpy(current_path, dir_table[dir_index].path);
    return 0;
}

/**
 * 创建目录
 */
int fs_mkdir(const char* name) {
    if (name == NULL || strlen(name) == 0) {
        return -1;
    }

    /* 检查是否已存在 */
    if (find_dir(name) >= 0) {
        return -1;
    }

    /* 查找空闲槽 */
    int slot = find_free_dir_slot();
    if (slot < 0) {
        return -1;
    }

    /* 创建目录 */
    dir_table[slot].in_use = 1;
    strcpy(dir_table[slot].name, name);
    dir_table[slot].parent_index = current_dir;

    /* 构建完整路径 */
    if (strcmp(current_path, "/") == 0) {
        strcpy(dir_table[slot].path, "/");
        strcat(dir_table[slot].path, name);
    } else {
        strcpy(dir_table[slot].path, current_path);
        strcat(dir_table[slot].path, "/");
        strcat(dir_table[slot].path, name);
    }

    return 0;
}

/**
 * 创建文件
 */
int fs_create(const char* name) {
    if (name == NULL || strlen(name) == 0) {
        return -1;
    }

    /* 检查是否已存在 */
    if (find_file(name) >= 0) {
        return -1;
    }

    /* 查找空闲槽 */
    int slot = find_free_file_slot();
    if (slot < 0) {
        return -1;
    }

    /* 创建文件 */
    file_table[slot].in_use = 1;
    strcpy(file_table[slot].name, name);
    file_table[slot].type = FS_TYPE_FILE;
    file_table[slot].size = 0;
    file_table[slot].data[0] = '\0';

    return slot;
}

/**
 * 删除文件
 */
int fs_remove(const char* name) {
    int file_index = find_file(name);
    if (file_index < 0) {
        return -1;
    }

    file_table[file_index].in_use = 0;
    file_table[file_index].size = 0;
    file_table[file_index].name[0] = '\0';

    return 0;
}

/**
 * 写入文件
 */
int fs_write(const char* name, const char* data, uint32_t size) {
    int file_index = find_file(name);
    if (file_index < 0) {
        /* 文件不存在，创建它 */
        file_index = fs_create(name);
        if (file_index < 0) {
            return -1;
        }
    }

    /* 如果 size 为 0，使用字符串长度 */
    if (size == 0) {
        size = strlen(data);
    }

    /* 检查大小限制 */
    if (size >= FS_MAX_FILE_SIZE) {
        size = FS_MAX_FILE_SIZE - 1;
    }

    /* 写入数据 */
    memcpy(file_table[file_index].data, data, size);
    file_table[file_index].data[size] = '\0';
    file_table[file_index].size = size;

    return size;
}

/**
 * 读取文件
 */
int fs_read(const char* name, char* buffer, uint32_t size) {
    int file_index = find_file(name);
    if (file_index < 0) {
        return -1;
    }

    /* 读取数据 */
    uint32_t read_size = file_table[file_index].size;
    if (read_size > size) {
        read_size = size;
    }

    memcpy(buffer, file_table[file_index].data, read_size);
    buffer[read_size] = '\0';

    return read_size;
}

/**
 * 获取文件信息
 */
int fs_stat(const char* name, fs_dirent* dirent) {
    /* 先查找文件 */
    int file_index = find_file(name);
    if (file_index >= 0) {
        strcpy(dirent->name, file_table[file_index].name);
        dirent->type = FS_TYPE_FILE;
        dirent->size = file_table[file_index].size;
        return 0;
    }

    /* 再查找目录 */
    int dir_index = find_dir(name);
    if (dir_index >= 0) {
        strcpy(dirent->name, dir_table[dir_index].name);
        dirent->type = FS_TYPE_DIR;
        dirent->size = 0;
        return 0;
    }

    return -1;
}

/**
 * 列出目录内容
 */
int fs_listdir(const char* path, fs_dirent* entries, int max_entries) {
    int count = 0;

    /* 列出目录 */
    for (int i = 0; i < FS_MAX_DIRS && count < max_entries; i++) {
        if (dir_table[i].in_use && dir_table[i].parent_index == current_dir) {
            strcpy(entries[count].name, dir_table[i].name);
            entries[count].type = FS_TYPE_DIR;
            entries[count].size = 0;
            count++;
        }
    }

    /* 列出文件 */
    for (int i = 0; i < FS_MAX_FILES && count < max_entries; i++) {
        if (file_table[i].in_use) {
            strcpy(entries[count].name, file_table[i].name);
            entries[count].type = FS_TYPE_FILE;
            entries[count].size = file_table[i].size;
            count++;
        }
    }

    return count;
}

/**
 * 检查文件是否存在
 */
int fs_exists(const char* name) {
    return (find_file(name) >= 0 || find_dir(name) >= 0) ? 1 : 0;
}
