#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/utils/logger.h"
#include "./router/router.h"
#include "./server/server.h"
#include "./lua/lua_config.h"
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>

#define DEFAULT_PORT 8080

struct watch_args {
    lua_State *L;
    const char *file;
};

static void *watcher_thread(void *arg) {
    struct watch_args *a = arg;
    struct stat st;
    time_t last = 0;
    while(1) {
        if(stat(a->file, &st) == 0) {
            if(st.st_mtime != last) {
                last = st.st_mtime;
                logger_info("routes changed, reloading %s", a->file);
                router_init(a->L, a->file);
                lua_getglobal(a->L, "port");
                if(lua_isinteger(a->L, -1)) {
                    int newp = (int)lua_tointeger(a->L, -1);
                    if(newp > 0) server_request_rebind(newp);
                }
                lua_pop(a->L,1);
                lua_getglobal(a->L, "routes");
                if(lua_istable(a->L, -1)) {
                    lua_getfield(a->L, -1, "port");
                    if(lua_isinteger(a->L, -1)) {
                        int newp = (int)lua_tointeger(a->L, -1);
                        if(newp > 0) server_request_rebind(newp);
                    }
                    lua_pop(a->L,1);
                }
                lua_pop(a->L,1);
            }
        }
        sleep(1);
    }
    return NULL;
}

int main(int argc, char **argv) {
    const char *routes_file = "routes.lua";
    int port = DEFAULT_PORT;
    int watch = 0;
    for(int i=1; i<argc; i++) {
        if(strcmp(argv[i], "--watch") == 0) {
            watch = 1;
            continue;
        }
        if(routes_file == NULL || strcmp(routes_file, "routes.lua") == 0) {
            routes_file = argv[i];
            continue;
        }
        port = atoi(argv[i]);
    }

    lua_State *L = lua_create_and_open();
    if(!L) {
        logger_error("Failed to initialize Lua");
        return 1;
    }

    if(!router_init(L, routes_file)) {
        logger_error("Failed to load routes");
        lua_close(L);
        return 1;
    }

    lua_getglobal(L, "port");
    if(lua_isinteger(L, -1)) {
        int p = (int)lua_tointeger(L, -1);
        if(p > 0) port = p;
    }
    lua_pop(L,1);
    if(port == DEFAULT_PORT) {
        lua_getglobal(L, "routes");
        if(lua_istable(L, -1)) {
            lua_getfield(L, -1, "port");
            if(lua_isinteger(L, -1)) {
                int p = (int)lua_tointeger(L, -1);
                if(p > 0) port = p;
            }
            lua_pop(L,1);
        }
        lua_pop(L,1);
    }

    pthread_t watcher = 0;
    if(watch) {
        struct watch_args *wargs = malloc(sizeof(*wargs));
        if(wargs) {
            wargs->L = L;
            wargs->file = routes_file;
        }
        pthread_create(&watcher, NULL, watcher_thread, wargs);
        pthread_detach(watcher);
    }

    if(!server_run(L, port)) {
        logger_error("Server failed to run");
        lua_close(L);
        return 1;
    }

    lua_close(L);
    return 0;
}
