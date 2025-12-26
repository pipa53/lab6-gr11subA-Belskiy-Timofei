#ifndef ARCHIVE_OPS_H
#define ARCHIVE_OPS_H

#define FUSE_USE_VERSION 31
#include <fuse3/fuse.h>

extern const struct fuse_operations archive_ops;

void archive_set_path(const char *path);

#endif
