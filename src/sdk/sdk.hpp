#pragma once
#include "common.hpp"

#include "interfaces/ibaseclientdll.hpp"
#include "interfaces/icliententitylist.hpp"
#include "interfaces/ivengineclient.hpp"

#define DEFINE_INTERFACE(type, name) inline type* name

DEFINE_INTERFACE(sdk::IBaseClientDLL, g_BaseClient);
DEFINE_INTERFACE(sdk::IClientEntityList, g_EntityList);
DEFINE_INTERFACE(sdk::IVEngineClient, g_EngineClient);

namespace sdk 
{
	void init_interfaces();

	uint32_t* create_interface(const char* mod_name, const char* interface_name);

	template <typename T>
	T* create_interface(const char* mod_name, const char* interface_name)
	{
		return reinterpret_cast<T*>(create_interface(mod_name, interface_name));
	}
}
