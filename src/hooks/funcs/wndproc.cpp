#pragma once
#include "hooks/hooks.hpp"

#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace theosis
{
	LRESULT hooks::wndproc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);

		return CallWindowProcA(g_Hooking->m_wndproc, hWnd, uMsg, wParam, lParam);
	}
}
