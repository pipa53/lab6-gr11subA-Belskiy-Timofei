#define FUSE_USE_VERSION 31

#include "archive_ops.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr,
                "Usage: %s <archive.tar> <mountpoint> [FUSE options]\n",
                argv[0]);
        return 1;
    }

    /* argv[1] — путь к tar архиву */
    archive_set_path(argv[1]);

    /* Формируем корректный argv для fuse_main */
    char *fuse_argv[argc];
    fuse_argv[0] = argv[0];
    fuse_argv[1] = argv[2];

    for (int i = 3; i < argc; i++)
    {
        fuse_argv[i - 1] = argv[i];
    }

    int fuse_argc = argc - 1;

    return fuse_main(fuse_argc, fuse_argv, &archive_ops, NULL);
}

