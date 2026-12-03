#pragma once

#ifndef WIN32_LEAN_AND_MEAN
	#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN

#ifndef NOMINMAX
	#define NOMINMAX
#endif // !NOMINMAX

#include <Windows.h>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <memory>
#include <type_traits>
#include <thread>
#include <chrono>
#include <fstream>

using namespace std::chrono_literals;
