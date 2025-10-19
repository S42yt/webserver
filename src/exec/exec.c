#include "exec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

char* exec_command_capture(const char* cmd, size_t *out_len) {
    FILE* pipe = popen(cmd, "r");
    if(!pipe) return NULL;
    size_t cap = 4096;
    char *buf = malloc(cap);
    if(!buf) {
        pclose(pipe);
        return NULL;
    }
    size_t len = 0;
    size_t n;
    while((n = fread(buf + len, 1, cap - len, pipe)) > 0) {
        len += n;
        if(len + 1 >= cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if(!tmp) break;
            buf = tmp;
        }
    }
    pclose(pipe);
    if(buf) buf[len] = '\0';
    if(out_len) *out_len = len;
    return buf;
}

char* exec_argv_capture(char *const argv[], size_t *out_len) {
    int pipefd[2];
    if(pipe(pipefd) == -1) return NULL;
    pid_t pid = fork();
    if(pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return NULL;
    }
    if(pid == 0) {
        close(pipefd[0]);
        if(dup2(pipefd[1], STDOUT_FILENO) == -1) _exit(127);
        if(dup2(pipefd[1], STDERR_FILENO) == -1) _exit(127);
        close(pipefd[1]);
        execvp(argv[0], argv);
        _exit(127);
    }
    close(pipefd[1]);
    size_t cap = 4096;
    char *buf = malloc(cap);
    if(!buf) {
        close(pipefd[0]);
        return NULL;
    }
    size_t len = 0;
    ssize_t n;
    while((n = read(pipefd[0], buf + len, cap - len)) > 0) {
        len += (size_t)n;
        if(len + 1 >= cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if(!tmp) break;
            buf = tmp;
        }
    }
    close(pipefd[0]);
    int status = 0;
    waitpid(pid, &status, 0);
    if(buf) buf[len] = '\0';
    if(out_len) *out_len = len;
    return buf;
}
