#include "memory.hpp"
#include <Psapi.h>

namespace utils
{
	static std::vector<uint8_t> get_pattern_bytes(const std::string_view ida_sig) {
		std::vector<uint8_t> bytes{};

		std::stringstream	stream(ida_sig.data());
		std::string			buffer;

		while (stream >> buffer) {
			if (buffer.size() > 2 || buffer.empty())
				continue;

			if (buffer[0] == '?')
				bytes.emplace_back(0);
			else
				bytes.emplace_back(static_cast<uint8_t>(std::strtoul(buffer.c_str(), nullptr, 16)));
		}

		return bytes;
	}

	uint8_t* find_pattern(const std::string_view mod, const std::string_view ida_sig)
	{
		HMODULE hMod = GetModuleHandleA(mod.data());
		if (!hMod)
			return nullptr;

		MODULEINFO me{ 0 };
		GetModuleInformation(GetCurrentProcess(), hMod, &me, sizeof(me));

		uint8_t* start	= static_cast<uint8_t*>(me.lpBaseOfDll);
		uint8_t* end	= start + me.SizeOfImage;

		const auto bytes = get_pattern_bytes(ida_sig);

		for (uint8_t* curr = start; curr != end; ++curr)
		{
			bool found = true;

			for (int i = 0; i < bytes.size(); ++i)
			{
				if (bytes.at(i) == 0 || *static_cast<uint8_t*>(curr + i) == bytes.at(i))
					continue;

				found = false;
				break;
			}

			if (!found)
				continue;

			return curr;
		}

		return nullptr;
	}

	uint32_t* get_vfunc(void* base_vtable, const uint32_t idx)
	{
		auto vtable = *reinterpret_cast<uint32_t***>(base_vtable);
		return vtable[idx];
	}
}
