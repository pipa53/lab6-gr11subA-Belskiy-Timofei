#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <pthread.h>

#include "stats.h"

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static unsigned long reads;
static unsigned long writes;
static unsigned long opens;
static unsigned long getattrs;
static unsigned long readdirs;
static unsigned long creates;
static unsigned long unlinks;
static unsigned long bytes_read;
static unsigned long bytes_written;

void init_stats(void)
{
    reads = 0;
    writes = 0;
    opens = 0;
    getattrs = 0;
    readdirs = 0;
    creates = 0;
    unlinks = 0;
    bytes_read = 0;
    bytes_written = 0;
}


void stat_read(size_t bytes)
{
    pthread_mutex_lock(&lock);
    reads++;
    bytes_read += bytes;
    pthread_mutex_unlock(&lock);
}

void stat_write(size_t bytes)
{
    pthread_mutex_lock(&lock);
    writes++;
    bytes_written += bytes;
    pthread_mutex_unlock(&lock);
}

void stat_open()
{
    pthread_mutex_lock(&lock);
    opens++;
    pthread_mutex_unlock(&lock);
}

void stat_getattr()
{
    pthread_mutex_lock(&lock);
    getattrs++;
    pthread_mutex_unlock(&lock);
}

void stat_readdir()
{
    pthread_mutex_lock(&lock);
    readdirs++;
    pthread_mutex_unlock(&lock);
}

void stat_create()
{
    pthread_mutex_lock(&lock);
    creates++;
    pthread_mutex_unlock(&lock);
}

void stat_unlink()
{
    pthread_mutex_lock(&lock);
    unlinks++;
    pthread_mutex_unlock(&lock);
}

int stats_getattr()
{
    return 0;
}

int stats_read(char *buf, size_t size, off_t offset)
{
    char tmp[512];

    int len = snprintf(
        tmp, sizeof(tmp),
        "reads: %lu\n"
        "writes: %lu\n"
        "opens: %lu\n"
        "getattrs: %lu\n"
        "readdirs: %lu\n"
        "creates: %lu\n"
        "unlinks: %lu\n"
        "bytes_read: %lu\n"
        "bytes_written: %lu\n",
        reads, writes, opens, getattrs,
        readdirs, creates, unlinks,
        bytes_read, bytes_written
    );

    if (offset >= len)
        return 0;

    if (offset + size > (size_t)len)
        size = len - offset;

    memcpy(buf, tmp + offset, size);
    return size;
}

