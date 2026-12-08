#include "detour_hook.hpp"
#include "MinHook.h"

namespace theosis::hooking
{
	DetourHook::DetourHook(const std::string_view name, void* detour, void* target)
		: m_name(name), m_detour(detour), m_target(target) 
	{}

	DetourHook::~DetourHook()
	{
		MH_RemoveHook(m_target);
	}

	void DetourHook::set(const std::string_view name, void* detour, void* target)
	{
		m_name		= name;
		m_detour	= detour;
		m_target	= target;

		if (auto s = MH_CreateHook(m_target, m_detour, &m_original); s != MH_OK)
			LOG_FATAL("Failed to create hook '{}' @ 0x{:X}. Err: {}", 
				m_name, reinterpret_cast<uint32_t>(m_target), MH_StatusToString(s));
	}

	void DetourHook::enable()
	{
		if (m_target == nullptr || m_detour == nullptr)
			return;

		if (auto s = MH_EnableHook(m_target); s != MH_OK)
			LOG_FATAL("Failed to enable hook '{}' @ 0x{:X}. Err: {}",
				m_name, reinterpret_cast<uint32_t>(m_target), MH_StatusToString(s));
	}

	void DetourHook::disable()
	{
		if (auto s = MH_DisableHook(m_target); s != MH_OK)
			LOG_FATAL("Failed to disable hook '{}' @ 0x{:X}. Err: {}",
				m_name, reinterpret_cast<uint32_t>(m_target), MH_StatusToString(s));
	}
}
