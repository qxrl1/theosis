#pragma once

#include "common.hpp"

#include <mutex>

extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}


namespace theosis
{
	class LuaEngine final
	{
	public:
		LuaEngine() = default;

		bool init();

		bool execute_str(const char* str);

		void kill();
	private:
		std::mutex m_mutex;
		lua_State* m_L;
	};

	inline std::unique_ptr<LuaEngine> g_lua;
}
