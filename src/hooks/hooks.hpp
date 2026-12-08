#pragma once
#include "common.hpp"

#include "hooking/detour_hook.hpp"

#include <d3d9.h>

namespace theosis
{
	struct hooks
	{
		// beginscene change later
		static HRESULT __stdcall present(IDirect3DDevice9* _this);
		static LRESULT wndproc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	};

	class Hooking final
	{
	public:
		Hooking();

		void enable();
		void disable();
	public:
		hooking::DetourHook m_present;
		
		WNDPROC m_wndproc{ nullptr };
	};

	inline std::unique_ptr<Hooking> g_Hooking;
}
