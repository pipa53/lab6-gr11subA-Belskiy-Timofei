CC=gcc
CFLAGS=-Wall -Wextra -std=c11 `pkg-config fuse3 --cflags`
LDFLAGS=`pkg-config fuse3 --libs` -larchive

all:
	$(CC) $(CFLAGS) archive_fs.c archive_ops.c -o archive_fs $(LDFLAGS)

clean:
	rm -f archive_fs
