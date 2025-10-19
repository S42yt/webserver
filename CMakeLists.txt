cmake_minimum_required(VERSION 3.5)
project(webserver C)

find_package(PkgConfig QUIET)
if(PKG_CONFIG_FOUND)
  pkg_check_modules(LUA lua5.3 lua)
endif()

if(LUA_FOUND)
  include_directories(${LUA_INCLUDE_DIRS})
  link_directories(${LUA_LIBRARY_DIRS})
  set(LUA_LIBS ${LUA_LIBRARIES})
else()
  find_path(LUA_INCLUDE_DIR lua.h)
  find_library(LUA_LIB lua)
  if(LUA_INCLUDE_DIR AND LUA_LIB)
    include_directories(${LUA_INCLUDE_DIR})
    set(LUA_LIBS ${LUA_LIB})
  else()
    message(FATAL_ERROR "Lua not found. Install Lua development files (brew install lua) or provide LUA paths.")
  endif()
endif()

set(SRC_FILES
  src/main.c
  src/server/server.c
  src/http/http.c
  src/router/router.c
  src/lua/lua_config.c
  src/exec/exec.c
  src/log.c
  src/utils/logger.c
)

add_executable(webserver ${SRC_FILES})
target_include_directories(webserver PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(webserver ${LUA_LIBS})

if(NOT DEFINED LUA_INCLUDE_DIR)
  if(LUA_FOUND)
    set(LUA_INCLUDE_DIR ${LUA_INCLUDE_DIRS})
  endif()
endif()

if(DEFINED LUA_INCLUDE_DIR)
  target_include_directories(webserver PRIVATE ${LUA_INCLUDE_DIR})
endif()

if(DEFINED LUA_LIB)
  target_link_libraries(webserver ${LUA_LIB})
endif()
