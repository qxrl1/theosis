#pragma once
#include "common.hpp"

namespace utils
{
	uint8_t* find_pattern(const std::string_view mod, const std::string_view ida_sig);
	uint32_t* get_vfunc(void* base_vtable, const uint32_t idx);
}
