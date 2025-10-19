#pragma once
#include <stddef.h>

char* exec_command_capture(const char* cmd, size_t *out_len);
char* exec_argv_capture(char *const argv[], size_t *out_len);
