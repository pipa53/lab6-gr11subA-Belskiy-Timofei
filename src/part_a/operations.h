#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <fuse3/fuse.h>

// Инициализация базовой директории
void set_source_dir(const char *path);

// Таблица операций FUSE
extern struct fuse_operations passthrough_ops;

#endif
