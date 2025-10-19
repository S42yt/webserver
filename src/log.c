#include "../include/log.h"
#include <stdio.h>
#include <time.h>

void log_request(const char *method, const char *path, int status) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("[%s] %s %s -> %d\n", timestamp, method, path, status);
}
