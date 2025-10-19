#include "router.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <lauxlib.h>

int router_init(lua_State *L, const char *routes_file) {
    if(luaL_dofile(L, routes_file) != LUA_OK) {
        fprintf(stderr, "router: failed to load %s: %s\n", routes_file, lua_tostring(L, -1));
        return 0;
    }
    return 1;
}

char* router_lookup(lua_State* L, const char* path, char** content_type_out) {
    lua_getglobal(L, "routes");
    if(!lua_istable(L, -1)) {
        lua_pop(L,1);
        return NULL;
    }
    lua_getfield(L, -1, path);
    if(!lua_istable(L, -1)) {
        lua_pop(L,2);
        return NULL;
    }
    lua_getfield(L, -1, "cmd");
    const char* cmd = NULL;
    if(lua_isstring(L, -1)) cmd = lua_tostring(L, -1);
    lua_getfield(L, -2, "content_type");
    const char* ctype = NULL;
    if(lua_isstring(L, -1)) ctype = lua_tostring(L, -1);
    if(ctype) *content_type_out = strdup(ctype);
    char* out = NULL;
    if(cmd) out = strdup(cmd);
    lua_pop(L,4);
    return out;
}

char** router_lookup_argv(lua_State* L, const char* path, char** content_type_out) {
    lua_getglobal(L, "routes");
    if(!lua_istable(L, -1)) {
        lua_pop(L,1);
        return NULL;
    }
    lua_getfield(L, -1, path);
    if(!lua_istable(L, -1)) {
        lua_pop(L,2);
        return NULL;
    }
    lua_getfield(L, -1, "cmd");
    if(!lua_istable(L, -1)) {
        lua_pop(L,3);
        return NULL;
    }
    size_t cap = 8;
    size_t n = 0;
    char **argv = malloc(sizeof(char*) * cap);
    if(!argv) {
        lua_pop(L,3);
        return NULL;
    }
    lua_Integer i = 1;
    while(1) {
        lua_rawgeti(L, -1, i);
        if(lua_isnil(L, -1)) {
            lua_pop(L,1);
            break;
        }
        if(lua_isstring(L, -1)) {
            const char *s = lua_tostring(L, -1);
            if(n + 1 >= cap) {
                cap *= 2;
                char **t = realloc(argv, sizeof(char*) * cap);
                if(!t) {
                    lua_pop(L,1);
                    break;
                }
                argv = t;
            }
            argv[n++] = strdup(s);
        }
        lua_pop(L,1);
        i++;
    }
    argv[n] = NULL;
    lua_getfield(L, -3, "content_type");
    const char* ctype = NULL;
    if(lua_isstring(L, -1)) ctype = lua_tostring(L, -1);
    if(ctype) *content_type_out = strdup(ctype);
    lua_pop(L,4);
    return argv;
}

void router_free_argv(char **argv) {
    if(!argv) return;
    for(size_t i=0; argv[i]; ++i) free(argv[i]);
    free(argv);
}
