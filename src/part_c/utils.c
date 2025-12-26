#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "utils.h"

static char source_dir[PATH_MAX];

void set_source_dir(const char *path)
{
    strncpy(source_dir, path, PATH_MAX - 1);
}

void build_full_path(char *fullpath, const char *path)
{
    snprintf(fullpath, PATH_MAX, "%s%s", source_dir, path);
}

