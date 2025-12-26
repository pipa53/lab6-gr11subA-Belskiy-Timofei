#define _POSIX_C_SOURCE 200809L

#include "archive_ops.h"

#include <archive.h>
#include <archive_entry.h>

#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

/* Путь к tar-архиву */
static char archive_path[4096];

/* Установка пути к архиву */
void archive_set_path(const char *path)
{
    strncpy(archive_path, path, sizeof(archive_path) - 1);
}

/* Логирование операций */
static void log_op(const char *op, const char *path, int res)
{
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    fprintf(stderr,
            "[%04d-%02d-%02d %02d:%02d:%02d] %s: %s (%d)\n",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min, tm->tm_sec,
            op, path, res);
}

/* getattr */
static int fs_getattr(const char *path, struct stat *st,
                      struct fuse_file_info *fi)
{
    (void)fi;
    memset(st, 0, sizeof(struct stat));

    if (strcmp(path, "/") == 0)
    {
        st->st_mode = S_IFDIR | 0555;
        st->st_nlink = 2;
        log_op("GETATTR", path, 0);
        return 0;
    }

    struct archive *a = archive_read_new();
    archive_read_support_format_tar(a);

    if (archive_read_open_filename(a, archive_path, 10240) != ARCHIVE_OK)
        return -ENOENT;

    struct archive_entry *entry;
    while (archive_read_next_header(a, &entry) == ARCHIVE_OK)
    {
        const char *name = archive_entry_pathname(entry);

        /* берём имя файла без пути */
        const char *base = strrchr(name, '/');
        base = base ? base + 1 : name;

        if (strcmp(base, path + 1) == 0)
        {
            st->st_mode = S_IFREG | 0444;
            st->st_nlink = 1;
            st->st_size = archive_entry_size(entry);

            archive_read_free(a);
            log_op("GETATTR", path, 0);
            return 0;
        }

        archive_read_data_skip(a);
    }

    archive_read_free(a);
    log_op("GETATTR", path, -ENOENT);
    return -ENOENT;
}

/* readdir */
static int fs_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
                      off_t offset, struct fuse_file_info *fi,
                      enum fuse_readdir_flags flags)
{
    (void)offset;
    (void)fi;
    (void)flags;

    if (strcmp(path, "/") != 0)
        return -ENOENT;

    filler(buf, ".", NULL, 0, 0);
    filler(buf, "..", NULL, 0, 0);

    struct archive *a = archive_read_new();
    archive_read_support_format_tar(a);

    if (archive_read_open_filename(a, archive_path, 10240) != ARCHIVE_OK)
        return -ENOENT;

    struct archive_entry *entry;
    while (archive_read_next_header(a, &entry) == ARCHIVE_OK)
    {
        const char *name = archive_entry_pathname(entry);

        /* берём имя файла без каталога */
        const char *base = strrchr(name, '/');
        base = base ? base + 1 : name;

        if (*base != '\0')
        {
            filler(buf, base, NULL, 0, 0);
        }

        archive_read_data_skip(a);
    }

    archive_read_free(a);
    log_op("READDIR", path, 0);
    return 0;
}

/* open */
static int fs_open(const char *path, struct fuse_file_info *fi)
{
    if ((fi->flags & O_ACCMODE) != O_RDONLY)
        return -EACCES;

    log_op("OPEN", path, 0);
    return 0;
}

/* read */
static int fs_read(const char *path, char *buf, size_t size,
                   off_t offset, struct fuse_file_info *fi)
{
    (void)offset;
    (void)fi;

    struct archive *a = archive_read_new();
    archive_read_support_format_tar(a);

    if (archive_read_open_filename(a, archive_path, 10240) != ARCHIVE_OK)
        return -ENOENT;

    struct archive_entry *entry;
    while (archive_read_next_header(a, &entry) == ARCHIVE_OK)
    {
        const char *name = archive_entry_pathname(entry);
        const char *base = strrchr(name, '/');
        base = base ? base + 1 : name;

        if (strcmp(base, path + 1) == 0)
        {
            ssize_t len = archive_read_data(a, buf, size);
            archive_read_free(a);

            log_op("READ", path, len);
            return len;
        }

        archive_read_data_skip(a);
    }

    archive_read_free(a);
    log_op("READ", path, -ENOENT);
    return -ENOENT;
}

const struct fuse_operations archive_ops =
{
    .getattr = fs_getattr,
    .readdir = fs_readdir,
    .open    = fs_open,
    .read    = fs_read
};

