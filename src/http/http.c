#include "http.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void parse_http_request(const char *raw_request, http_request *req) {
    memset(req, 0, sizeof(*req));
    sscanf(raw_request, "%15s %2047s HTTP", req->method, req->path);
    char *q = strchr(req->path, '?');
    if(q) {
        *q = '\0';
        strncpy(req->query, q+1, MAX_PATH-1);
    }
    const char *cl_str = strstr(raw_request, "Content-Length:");
    if(cl_str) {
        int clen = 0;
        sscanf(cl_str, "Content-Length: %d", &clen);
        if(clen > 0) {
            const char *body_start = strstr(raw_request, "\r\n\r\n");
            if(body_start) {
                body_start += 4;
                req->body_len = clen;
                req->body = malloc(clen + 1);
                strncpy(req->body, body_start, clen);
                req->body[clen] = '\0';
            }
        }
    }
}

void send_response(int client_fd, int status, const char *content_type, const char *body) {
    char header[512];
    size_t body_len = body ? strlen(body) : 0;
    const char *status_text = "OK";
    if(status == 400) status_text = "Bad Request";
    else if(status == 404) status_text = "Not Found";
    else if(status == 405) status_text = "Method Not Allowed";
    else if(status == 500) status_text = "Internal Server Error";
    else if(status == 501) status_text = "Not Implemented";
    snprintf(header, sizeof(header),
             "HTTP/1.1 %d %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n",
             status, status_text, content_type, body_len);
    send(client_fd, header, strlen(header), 0);
    if(body_len > 0) send(client_fd, body, body_len, 0);
}
