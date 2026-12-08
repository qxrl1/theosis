#pragma once
#include "common.hpp"

#include <d3d9.h>

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"

namespace theosis
{
	class Renderer final
	{
	public:
		explicit Renderer();

		bool init();
		void destroy();

		void new_frame();
		void end_frame();
	private:
		IDirect3DDevice9* m_device { nullptr };
	};

	inline std::unique_ptr<Renderer> g_renderer;
}
