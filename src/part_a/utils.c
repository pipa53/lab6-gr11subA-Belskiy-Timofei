#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <limits.h>


// Базовая директория реальной файловой системы
static const char *source_dir;

// Установка базовой директории
void utils_set_source(const char *path)
{
    source_dir = path;
}

// Формирование полного пути до реального файла
void build_full_path(char *fullpath, const char *path)
{
    snprintf(fullpath, PATH_MAX, "%s%s", source_dir, path);
}

// Логирование операций файловой системы
void log_operation(const char *op, const char *path, int result)
{
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    char timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(stderr, "[%s] %s: %s (%d)\n", timebuf, op, path, result);
}

