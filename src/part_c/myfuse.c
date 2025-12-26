#define FUSE_USE_VERSION 31
#define _POSIX_C_SOURCE 200809L

#include <fuse3/fuse.h>
#include <stdio.h>
#include <stdlib.h>

#include "operations.h"
#include "stats.h"

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <source_dir> <mountpoint>\n", argv[0]);
        return 1;
    }

    init_stats();
    set_source_dir(argv[1]);

    return fuse_main(argc - 1, argv + 1, &passthrough_ops, NULL);
}

