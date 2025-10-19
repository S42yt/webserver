#include "../../include/utils/logger.h"
#include <stdarg.h>
#include <time.h>
#include <string.h>

static void timestamp(char *buf, size_t n) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buf, n, "%Y-%m-%d %H:%M:%S", tm_info);
}

void logger_info(const char *fmt, ...) {
    char ts[32];
    timestamp(ts, sizeof(ts));
    printf("[%s] [INFO] ", ts);
    va_list ap;
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
}

void logger_error(const char *fmt, ...) {
    char ts[32];
    timestamp(ts, sizeof(ts));
    fprintf(stderr, "[%s] [ERROR] ", ts);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
}

void logger_request(const char *method, const char *path, int status) {
    char ts[32];
    timestamp(ts, sizeof(ts));
    printf("[%s] %s %s -> %d\n", ts, method, path, status);
}
