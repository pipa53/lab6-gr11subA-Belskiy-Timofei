#define _POSIX_C_SOURCE 200809L
#define FUSE_USE_VERSION 31

#include <fuse3/fuse.h>
#include "operations.h"

#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <dirent.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <limits.h>


// Вспомогательные функции из utils.c
void utils_set_source(const char *path);
void build_full_path(char *fullpath, const char *path);
void log_operation(const char *op, const char *path, int result);

// Получение атрибутов файла или директории
static int fs_getattr(
    const char *path,
    struct stat *stbuf,
    struct fuse_file_info *fi)
{
    (void) fi;

    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int res = lstat(fullpath, stbuf);
    if (res == -1)
        res = -errno;

    log_operation("GETATTR", path, res);
    return res;
}

// Чтение содержимого директории
static int fs_readdir(
    const char *path,
    void *buf,
    fuse_fill_dir_t filler,
    off_t offset,
    struct fuse_file_info *fi,
    enum fuse_readdir_flags flags)
{
    (void) offset;
    (void) fi;
    (void) flags;

    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    DIR *dp = opendir(fullpath);
    if (!dp)
    {
        int err = -errno;
        log_operation("READDIR", path, err);
        return err;
    }

    struct dirent *de;
    while ((de = readdir(dp)) != NULL)
        filler(buf, de->d_name, NULL, 0, 0);

    closedir(dp);
    log_operation("READDIR", path, 0);
    return 0;
}

// Открытие файла
static int fs_open(const char *path, struct fuse_file_info *fi)
{
    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int fd = open(fullpath, fi->flags);
    if (fd == -1)
    {
        int err = -errno;
        log_operation("OPEN", path, err);
        return err;
    }

    close(fd);
    log_operation("OPEN", path, 0);
    return 0;
}

// Чтение из файла
static int fs_read(
    const char *path,
    char *buf,
    size_t size,
    off_t offset,
    struct fuse_file_info *fi)
{
    (void) fi;

    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int fd = open(fullpath, O_RDONLY);
    if (fd == -1)
    {
        int err = -errno;
        log_operation("READ", path, err);
        return err;
    }

    int res = pread(fd, buf, size, offset);
    if (res == -1)
        res = -errno;

    close(fd);
    log_operation("READ", path, res);
    return res;
}

// Запись в файл
static int fs_write(
    const char *path,
    const char *buf,
    size_t size,
    off_t offset,
    struct fuse_file_info *fi)
{
    (void) fi;

    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int fd = open(fullpath, O_WRONLY);
    if (fd == -1)
    {
        int err = -errno;
        log_operation("WRITE", path, err);
        return err;
    }

    int res = pwrite(fd, buf, size, offset);
    if (res == -1)
        res = -errno;

    close(fd);
    log_operation("WRITE", path, res);
    return res;
}

// Создание файла
static int fs_create(
    const char *path,
    mode_t mode,
    struct fuse_file_info *fi)
{
    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int fd = open(fullpath, fi->flags, mode);
    if (fd == -1)
    {
        int err = -errno;
        log_operation("CREATE", path, err);
        return err;
    }

    close(fd);
    log_operation("CREATE", path, 0);
    return 0;
}

// Удаление файла
static int fs_unlink(const char *path)
{
    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int res = unlink(fullpath);
    if (res == -1)
        res = -errno;

    log_operation("UNLINK", path, res);
    return res;
}

// Создание директории
static int fs_mkdir(const char *path, mode_t mode)
{
    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int res = mkdir(fullpath, mode);
    if (res == -1)
        res = -errno;

    log_operation("MKDIR", path, res);
    return res;
}

// Удаление директории
static int fs_rmdir(const char *path)
{
    char fullpath[PATH_MAX];
    build_full_path(fullpath, path);

    int res = rmdir(fullpath);
    if (res == -1)
        res = -errno;

    log_operation("RMDIR", path, res);
    return res;
}

// Таблица операций FUSE
struct fuse_operations passthrough_ops =
{
    .getattr = fs_getattr,
    .readdir = fs_readdir,
    .open    = fs_open,
    .read    = fs_read,
    .write   = fs_write,
    .create  = fs_create,
    .unlink  = fs_unlink,
    .mkdir   = fs_mkdir,
    .rmdir   = fs_rmdir
};

// Установка базовой директории
void set_source_dir(const char *path)
{
    utils_set_source(path);
}

