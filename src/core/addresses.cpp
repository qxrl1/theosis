#include "addresses.hpp"
#include "signatures.hpp"
#include "utils/memory.hpp"

namespace theosis
{
	Addresses::Addresses() : m_hwnd(FindWindowW(L"Valve001", NULL)) {}

	void Addresses::scan_patterns()
	{
		d3d9 = *reinterpret_cast<uint32_t**>(utils::find_pattern("shaderapidx9.dll", sigs::D3D9_SIG) + 0x01);
	}
}
