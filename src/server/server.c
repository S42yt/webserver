#include "server.h"
#include "../http/http.h"
#include "../router/router.h"
#include "../exec/exec.h"
#include "../../include/utils/logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define BACKLOG 10
#define BUF_SIZE 16384

static int server_fd = -1;
static volatile int requested_port = 0;

void server_request_rebind(int new_port) {
    requested_port = new_port;
    if(server_fd != -1) close(server_fd);
}

static void handle_sigint(int _) {
    if(server_fd != -1) close(server_fd);
    logger_info("Shutting down");
    exit(0);
}

int server_run(lua_State *L, int port) {
    signal(SIGINT, handle_sigint);
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd < 0) {
        perror("socket");
        return 0;
    }
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if(bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 0;
    }
    if(listen(server_fd, BACKLOG) < 0) {
        perror("listen");
        return 0;
    }
    logger_info("Listening on 0.0.0.0:%d", port);

    while(1) {
        /* If a rebind was requested, close and rebind to new port */
        if(requested_port != 0) {
            int newp = requested_port;
            requested_port = 0;
            close(server_fd);
            server_fd = socket(AF_INET, SOCK_STREAM, 0);
            if(server_fd < 0) {
                perror("socket");
                return 0;
            }
            int opt = 1;
            setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
            struct sockaddr_in addr;
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = INADDR_ANY;
            addr.sin_port = htons(newp);
            if(bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
                perror("bind");
                return 0;
            }
            if(listen(server_fd, BACKLOG) < 0) {
                perror("listen");
                return 0;
            }
            logger_info("Rebound and listening on 0.0.0.0:%d", newp);
        }
        struct sockaddr_in cli;
        socklen_t cli_len = sizeof(cli);
        int client = accept(server_fd, (struct sockaddr*)&cli, &cli_len);
        if(client < 0) {
            perror("accept");
            continue;
        }
        char buf[BUF_SIZE];
        ssize_t r = recv(client, buf, sizeof(buf)-1, 0);
        if(r <= 0) {
            close(client);
            continue;
        }
        buf[r] = '\0';
        http_request req;
        parse_http_request(buf, &req);
        if(strcmp(req.method, "GET") != 0 && strcmp(req.method, "POST") != 0) {
            send_response(client, 405, "text/plain", "405 Method Not Allowed\n");
            logger_request(req.method, req.path, 405);
            if(req.body) free(req.body);
            close(client);
            continue;
        }
        char *content_type = strdup("text/plain; charset=utf-8");
        char **argv = router_lookup_argv(L, req.path, &content_type);
        size_t outlen = 0;
        char *out = NULL;
        if(argv) {
            out = exec_argv_capture(argv, &outlen);
            router_free_argv(argv);
        } else {
            char *cmd = router_lookup(L, req.path, &content_type);
            if(!cmd) {
                send_response(client, 404, content_type, "404 Not Found\n");
                logger_request(req.method, req.path, 404);
                free(content_type);
                if(req.body) free(req.body);
                close(client);
                continue;
            }
            out = exec_command_capture(cmd, &outlen);
            free(cmd);
        }
        if(!out) {
            send_response(client, 500, content_type, "500 Internal Server Error\n");
            logger_request(req.method, req.path, 500);
            free(content_type);
            if(req.body) free(req.body);
            close(client);
            continue;
        }
        send_response(client, 200, content_type, out);
        logger_request(req.method, req.path, 200);
        free(out);
        free(content_type);
        if(req.body) free(req.body);
        close(client);
    }
    return 1;
}
