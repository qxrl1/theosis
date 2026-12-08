#include "hooks.hpp"
#include "MinHook.h"

#include "renderer/renderer.hpp"
#include "core/addresses.hpp"

namespace theosis
{
	Hooking::Hooking()
	{
		if (auto s = MH_Initialize(); s != MH_OK)
		{
			LOG_FATAL("Failed to initialize hooking: {}", MH_StatusToString(s));
			return;
		}

		auto device = **reinterpret_cast<IDirect3DDevice9****>(g_address->d3d9);
		m_present.set("D3D9_PRESENT", hooks::present, device[41]);
	}

	void Hooking::enable()
	{
		m_present.enable();

		m_wndproc = reinterpret_cast<WNDPROC>(SetWindowLongPtr(g_address->m_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(hooks::wndproc)));
	}

	void Hooking::disable()
	{
		m_present.disable();

		SetWindowLongPtr(g_address->m_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(m_wndproc));

		MH_Uninitialize();
	}
}
