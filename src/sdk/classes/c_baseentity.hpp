#pragma once
#include "netvars/netvars.hpp"
#include "utils/memory.hpp"

#include "sdk/classes/client_class.hpp"
#include "sdk/misc/vectors.hpp"

// IClientRenderable = 0x04
// IClientNetworkable = 0x08
// IClientThinkable = 0x0C
// IClientModelRenderable = 0x10

namespace {
	struct IClientNetworkable
	{
		sdk::ClientClass* get_client_class() {
			using fn = sdk::ClientClass*(__cdecl*)();
			return (reinterpret_cast<fn>(utils::get_vfunc(this, 2)))();
		}
	};

	struct CCollisionProperty
	{
		const sdk::vec3& get_mins() {
			using fn = sdk::vec3&(*)(void* _this);
			auto v = *reinterpret_cast<uint32_t***>(this);
			return (reinterpret_cast<fn>(v[22]))(this);
		}

		const sdk::vec3& get_maxs() {
			using fn = sdk::vec3&(*)(void* _this);
			auto v = *reinterpret_cast<uint32_t***>(this);
			return (reinterpret_cast<fn>(v[23]))(this);
		}
	};
}

namespace sdk
{
	class C_BaseEntity
	{
	public:
		OFFSET(sdk::vec3, get_origin, "CBaseEntity->m_vecOrigin");
		OFFSET(int, team, "CBaseEntity->m_iTeamNum");
	public:
		IClientNetworkable* get_client_networkable()
		{
			return reinterpret_cast<IClientNetworkable*>((uint32_t)this + 0x08);
		}

		CCollisionProperty* get_collision()
		{
			using fn = CCollisionProperty*(*)(void*);
			return (reinterpret_cast<fn>(utils::get_vfunc(this, 3)))(this);
		}
	};
}
