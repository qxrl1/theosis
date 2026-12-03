#include "common.hpp"
#include "logger/logger.hpp"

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

	while (!(GetAsyncKeyState(VK_DELETE) & 0x01))
		std::this_thread::sleep_for(100ms);

	LOG_INFO("Farewell!");

	g_logger->kill();

	FreeLibraryAndExitThread(hModule, 0);
}
