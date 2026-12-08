#include "renderer.hpp"
#include "core/addresses.hpp"

namespace theosis
{
	Renderer::Renderer() {}

	bool Renderer::init()
	{
		if (g_address->d3d9 == nullptr || *(uint32_t**)g_address->d3d9 == nullptr)
		{
			LOG_FATAL("D3D9 not found");
			return false;
		}

		m_device = *reinterpret_cast<IDirect3DDevice9**>(g_address->d3d9);

		ImGui::CreateContext();

		ImGui_ImplWin32_Init(g_address->m_hwnd);
		ImGui_ImplDX9_Init(m_device);

		return true;
	}

	void Renderer::destroy()
	{
		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}

	void Renderer::new_frame()
	{
		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
	}

	void Renderer::end_frame()
	{
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
	}
}
