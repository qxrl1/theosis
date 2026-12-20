include(FetchContent)

message("LUA")

FetchContent_Declare(
	lua
	GIT_REPOSITORY https://github.com/lua/lua
	GIT_TAG v5.5.1
)
FetchContent_MakeAvailable(lua)

file(GLOB LUA_SRC
	"${lua_SOURCE_DIR}/*.c"
	"${lua_SOURCE_DIR}/*.h"
)
list(REMOVE_ITEM LUA_SRC "${lua_SOURCE_DIR}/onelua.c")

add_library(lua STATIC "${LUA_SRC}")
target_include_directories(lua PUBLIC "${lua_SOURCE_DIR}")
