CC=gcc
CFLAGS=-Wall -Wextra -std=c11 `pkg-config fuse3 --cflags`
LDFLAGS=`pkg-config fuse3 --libs`

all:
	$(CC) $(CFLAGS) myfuse.c operations.c utils.c stats.c -o myfuse $(LDFLAGS)

clean:
	rm -f myfuse

