#include "common.hpp"
#include "logger/logger.hpp"
#include "sdk/sdk.hpp"
#include "netvars/netvars.hpp"
#include "core/addresses.hpp"
#include "renderer/renderer.hpp"
#include "menu/menu.hpp"
#include "hooks/hooks.hpp"
#include "lua/lua.hpp"

namespace theosis 
{
	bool __stdcall main_thread(const HMODULE hModule);
}

BOOL WINAPI DllMain(const HMODULE hModule, const DWORD dwReason, [[maybe_unused]] LPVOID reserved)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hModule);
		
		if (const auto thread = CreateThread(nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(theosis::main_thread), hModule, 0, nullptr))
			CloseHandle(thread);
	}

	return TRUE;
}

bool __stdcall theosis::main_thread(const HMODULE hModule)
{
	g_logger->init("theosis console");
	LOG_INFO("Initializing cheat");

	sdk::init_interfaces();
	netvars::get_netvars(g_BaseClient);

	g_address = std::make_unique<Addresses>();
	g_address->scan_patterns();

	g_renderer = std::make_unique<Renderer>();
	if (!g_renderer->init())
	{
		LOG_FATAL("Failed to init renderer");
	}

	g_lua = std::make_unique<LuaEngine>();
	if (!g_lua->init())
	{
		LOG_FATAL("Failed to initialize lua.");
	}
	
	g_menu = std::make_unique<Menu>();

	g_Hooking = std::make_unique<Hooking>();
	g_Hooking->enable();

	LOG_INFO("Done");
	LOG_INFO("0x{:X}", (uint32_t)g_EntityList->GetClientEntity(1));

	while (!(GetAsyncKeyState(VK_DELETE) & 0x01))
		std::this_thread::sleep_for(100ms);

	LOG_INFO("Farewell!");

	g_Hooking->disable();
	g_lua->kill();
	g_logger->kill();

	FreeLibraryAndExitThread(hModule, 0);
}
