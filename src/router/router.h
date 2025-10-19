#pragma once

#include <lua.h>

int router_init(lua_State *L, const char *routes_file);
char* router_lookup(lua_State *L, const char *path, char **content_type_out);
char** router_lookup_argv(lua_State *L, const char *path, char **content_type_out);
void router_free_argv(char **argv);
char** router_lookup_argv(lua_State *L, const char *path, char **content_type_out);

void router_free_argv(char **argv);
