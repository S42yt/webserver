#pragma once
#include <lua.h>

int server_run(lua_State *L, int port);
void server_request_rebind(int new_port);
