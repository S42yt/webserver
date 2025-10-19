#pragma once

#include <stddef.h>

#define MAX_PATH 2048
#define MAX_METHOD 16

typedef struct {
    char method[MAX_METHOD];
    char path[MAX_PATH];
    char query[MAX_PATH];
    char *body;
    size_t body_len;
} http_request;

typedef struct {
    int status_code;
    char *content_type;
    char *body;
    size_t body_len;
} http_response;

void parse_http_request(const char *raw_request, http_request *req);
void send_response(int client_fd, int status, const char *content_type, const char *body);
