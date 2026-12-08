#pragma once
#include "common.hpp"

#include "imgui.h"

namespace theosis
{
	class Menu final
	{
	public:
		explicit Menu();

		void render();
	private:
		ImVec2 m_size{ 370, 500 };
	};

	inline std::unique_ptr<Menu> g_menu;
}
