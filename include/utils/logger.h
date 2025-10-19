#pragma once

#include <stdio.h>

void logger_info(const char *fmt, ...);
void logger_error(const char *fmt, ...);
void logger_request(const char *method, const char *path, int status);
