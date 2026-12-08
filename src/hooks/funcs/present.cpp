#include "hooks/hooks.hpp"

#include "renderer/renderer.hpp"
#include "menu/menu.hpp"
#include "features/features.hpp"

namespace theosis
{
	HRESULT __stdcall hooks::present(IDirect3DDevice9* _this)
	{
		g_renderer->new_frame();

		for (const auto& feature : g_features)
			feature->on_render();

		g_menu->render();

		g_renderer->end_frame();

		return g_Hooking->m_present.get_original<decltype(&present)>()(_this);
	}
}
