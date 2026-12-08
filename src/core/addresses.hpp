#pragma once
#include "common.hpp"

namespace theosis
{
	class Addresses final 
	{
	public:
		explicit Addresses();

		void scan_patterns();

	public:
		HWND m_hwnd	{ nullptr };

		uint32_t* d3d9 { nullptr };
	};

	inline std::unique_ptr<Addresses> g_address;
}
