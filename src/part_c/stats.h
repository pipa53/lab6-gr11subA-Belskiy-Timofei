#pragma once

#include <stddef.h>

void init_stats();

void stat_read(size_t bytes);
void stat_write(size_t bytes);
void stat_open();
void stat_getattr();
void stat_readdir();
void stat_create();
void stat_unlink();

int stats_getattr();
int stats_read(char *buf, size_t size, off_t offset);

