#pragma once
#include "sdk/sdk.hpp"

#include "lua/lua.hpp"

// bs testing

namespace lua::theosis
{
	static int get_local(lua_State* l);

	static luaL_Reg funcs[] = {
		{ "get_local", get_local },
		{ NULL, NULL }
	};

	static int get_local(lua_State* l)
	{
		auto me = g_EntityList->GetClientEntity(1);
		if (me == nullptr)
		{
			lua_pushnil(l);
			return 1;
		}

		lua_pushlightuserdata(l, me);
		return 1;
	}

	void open_theosislib(lua_State* l)
	{
		luaL_newlib(l, funcs);		// stack: [ [funcs...] ]
		lua_setglobal(l, "theosis"); // pop stack
	}
}
