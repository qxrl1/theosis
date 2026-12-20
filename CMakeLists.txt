cmake_minimum_required(VERSION 3.20)
project(theosis DESCRIPTION "Insurgency 2014 internal cheat" LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(THEOSIS_SRC "${CMAKE_SOURCE_DIR}/src")

file(GLOB_RECURSE THEOSIS_FILES "${THEOSIS_SRC}/**.cpp")

# - dependencies -------------------
message(STATUS "Fetching libraries")
include(cmake/minhook.cmake)
include(cmake/imgui.cmake)
include(cmake/lua.cmake)
message(STATUS "Done")
# ----------------------------------

add_library(theosis SHARED "${THEOSIS_FILES}")

target_link_libraries(theosis PRIVATE minhook imgui lua)
target_include_directories(theosis PRIVATE "${THEOSIS_SRC}")
target_precompile_headers(theosis PRIVATE "${THEOSIS_SRC}/common.hpp")
