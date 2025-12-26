#pragma once

#include <fuse3/fuse.h>

extern struct fuse_operations passthrough_ops;

void set_source_dir(const char *path);

