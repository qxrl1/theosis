#pragma once

#include "common.hpp"

namespace theosis::hooking
{
	class DetourHook
	{
	public:
		DetourHook() = default;
		~DetourHook();
		explicit DetourHook(const std::string_view name, void* detour, void* target);

		void set(const std::string_view name, void* detour, void* target);

		void enable();
		void disable();

		template <typename T>
		inline T get_original() noexcept
		{
			return static_cast<T>(m_original);
		}

	private:
		std::string m_name;

		void* m_detour		{ nullptr };
		void* m_target		{ nullptr };
		void* m_original	{ nullptr };
	};
}
