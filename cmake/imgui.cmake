include(FetchContent)

FetchContent_Declare(
	imgui
	GIT_REPOSITORY https://www.github.com/ocornut/imgui
	GIT_TAG v1.93.1
	GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(imgui)

message(imgui)

file(GLOB IMGUI_SRC
	"${imgui_SOURCE_DIR}/*.cpp"
	"${imgui_SOURCE_DIR}/*.h"
	"${imgui_SOURCE_DIR}/backends/imgui_impl_dx9.cpp"
	"${imgui_SOURCE_DIR}/backends/imgui_impl_dx9.h"
	"${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp"
	"${imgui_SOURCE_DIR}/backends/imgui_impl_win32.h"
)

add_library(imgui STATIC "${IMGUI_SRC}")
target_include_directories(imgui PUBLIC 
	"${imgui_SOURCE_DIR}"
	"${imgui_SOURCE_DIR}/backends"
)	
