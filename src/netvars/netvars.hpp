#pragma once
#include "common.hpp"
#include "sdk/interfaces/ibaseclientdll.hpp"
#include <type_traits>

namespace netvars 
{
	void get_netvars(sdk::IBaseClientDLL* client);
	uint32_t get_offset(const char* name);
}

#define OFFSET(type, name, offset)																\
type name () {																					\
	static const uint32_t o = netvars::get_offset(offset);										\
	return *reinterpret_cast<std::add_pointer_t<type>>(reinterpret_cast<uint32_t>(this) + o);	\
}
