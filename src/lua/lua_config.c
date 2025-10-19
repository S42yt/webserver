#include "lua_config.h"
#include <lauxlib.h>
#include <lualib.h>
#include <stdlib.h>

lua_State* lua_create_and_open() {
    lua_State* L = luaL_newstate();
    if(!L) return NULL;
    luaL_openlibs(L);
    return L;
}
