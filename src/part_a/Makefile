CC=gcc
CFLAGS=-Wall -Wextra -std=c11 `pkg-config fuse3 --cflags`
LDFLAGS=`pkg-config fuse3 --libs`

SRC=myfuse.c operations.c utils.c
TARGET=myfuse

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
