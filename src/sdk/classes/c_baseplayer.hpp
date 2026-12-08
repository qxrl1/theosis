#pragma once
#include "c_baseentity.hpp"

namespace sdk
{
	class C_BasePlayer : public C_BaseEntity
	{
	public:
		OFFSET(int, health, "CBasePlayer->m_iHealth");
	};
}
