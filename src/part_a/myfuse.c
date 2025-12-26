#define FUSE_USE_VERSION 31

#include <fuse3/fuse.h>
#include <stdio.h>
#include "operations.h"

// Точка входа программы
int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <source_dir> <mount_point>\n", argv[0]);
        return 1;
    }

    set_source_dir(argv[1]);

    for (int i = 1; i < argc - 1; i++)
        argv[i] = argv[i + 1];
    argc--;

    return fuse_main(argc, argv, &passthrough_ops, NULL);
}

