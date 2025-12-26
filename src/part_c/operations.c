#define _POSIX_C_SOURCE 200809L
#define FUSE_USE_VERSION 31

#include <fuse3/fuse.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <limits.h>

#include "operations.h"
#include "utils.h"
#include "stats.h"

static int is_stats(const char *path)
{
    return strcmp(path, "/.stats") == 0;
}

static int fs_getattr(const char *path, struct stat *st, struct fuse_file_info *fi)
{
    (void) fi;
    stat_getattr();

    memset(st, 0, sizeof(struct stat));

    if (is_stats(path))
    {
        st->st_mode = S_IFREG | 0444;
        st->st_nlink = 1;
        st->st_size = 256;
        return 0;
    }

    char full[PATH_MAX];
    build_full_path(full, path);

    if (lstat(full, st) == -1)
        return -errno;

    return 0;
}

static int fs_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
                      off_t offset, struct fuse_file_info *fi,
                      enum fuse_readdir_flags flags)
{
    (void) offset;
    (void) fi;
    (void) flags;

    stat_readdir();

    char full[PATH_MAX];
    build_full_path(full, path);

    DIR *dp = opendir(full);
    if (!dp)
        return -errno;

    filler(buf, ".", NULL, 0, 0);
    filler(buf, "..", NULL, 0, 0);
    filler(buf, ".stats", NULL, 0, 0);

    struct dirent *de;
    while ((de = readdir(dp)) != NULL)
        filler(buf, de->d_name, NULL, 0, 0);

    closedir(dp);
    return 0;
}

static int fs_open(const char *path, struct fuse_file_info *fi)
{
    stat_open();

    if (is_stats(path))
        return 0;

    char full[PATH_MAX];
    build_full_path(full, path);

    int fd = open(full, fi->flags);
    if (fd == -1)
        return -errno;

    close(fd);
    return 0;
}

static int fs_read(const char *path, char *buf, size_t size,
                   off_t offset, struct fuse_file_info *fi)
{
    (void) fi;

    if (is_stats(path))
        return stats_read(buf, size, offset);

    char full[PATH_MAX];
    build_full_path(full, path);

    int fd = open(full, O_RDONLY);
    if (fd == -1)
        return -errno;

    int res = pread(fd, buf, size, offset);
    if (res >= 0)
        stat_read(res);

    close(fd);
    return res < 0 ? -errno : res;
}

static int fs_write(const char *path, const char *buf, size_t size,
                    off_t offset, struct fuse_file_info *fi)
{
    (void) fi;

    char full[PATH_MAX];
    build_full_path(full, path);

    int fd = open(full, O_WRONLY);
    if (fd == -1)
        return -errno;

    int res = pwrite(fd, buf, size, offset);
    if (res >= 0)
        stat_write(res);

    close(fd);
    return res < 0 ? -errno : res;
}

static int fs_create(const char *path, mode_t mode, struct fuse_file_info *fi)
{
    (void) fi;
    stat_create();

    char full[PATH_MAX];
    build_full_path(full, path);

    int fd = creat(full, mode);
    if (fd == -1)
        return -errno;

    close(fd);
    return 0;
}

static int fs_unlink(const char *path)
{
    stat_unlink();

    char full[PATH_MAX];
    build_full_path(full, path);

    if (unlink(full) == -1)
        return -errno;

    return 0;
}

struct fuse_operations passthrough_ops =
{
    .getattr = fs_getattr,
    .readdir = fs_readdir,
    .open    = fs_open,
    .read    = fs_read,
    .write   = fs_write,
    .create  = fs_create,
    .unlink  = fs_unlink
};

