#pragma once
#include "lua.hpp"

#include "libs/theosis.hpp"

namespace theosis
{
	bool LuaEngine::init()
	{
		if (m_L = luaL_newstate(); m_L == nullptr)
		{
			LOG_FATAL("some bullshit happened trying to initialize lua");
			return false;
		}

		luaL_openlibs(m_L);

		lua::theosis::open_theosislib(m_L);

		return true;
	}

	bool LuaEngine::execute_str(const char* str)
	{
		const std::lock_guard<std::mutex> lock(m_mutex);

		if (luaL_dostring(m_L, str) != LUA_OK)
		{
			auto err = luaL_tolstring(m_L, -1, NULL); // -1 = top of the stack;
			lua_pop(m_L, 1);

			LOG_FATAL("Failed to execute string: {}", err);
			return false;
		}

		LOG_INFO("Successfully executed lua string.");
		return true;
	}

	void LuaEngine::kill()
	{
		if (m_L)
			lua_close(m_L);
	}
}
