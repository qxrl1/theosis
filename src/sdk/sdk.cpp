#include "sdk.hpp"
#include "constants/interfaces.hpp"

#define GET_INTERFACE(type, name, mod, iname) name = sdk::create_interface<type>(mod, iname)

class InterfaceReg final {
private:
	using create_interface_t = uint32_t*(*)();
public:
	create_interface_t	create;	//0x0000
	const char*			name;	//0x0004
	InterfaceReg*		next;	//0x0008
};								//Size: 0x000C

namespace sdk 
{
	void init_interfaces()		
	{
		GET_INTERFACE(IBaseClientDLL, g_BaseClient, "client.dll", consts::i::VCLIENTDLL);
		GET_INTERFACE(IClientEntityList, g_EntityList, "client.dll", consts::i::VCLIENTENTITYLIST);
		GET_INTERFACE(IVEngineClient, g_EngineClient, "engine.dll", consts::i::VENGINECLIENT);
	}	

	uint32_t* create_interface(const char* mod_name, const char* interface_name)
	{
		HMODULE hModule = GetModuleHandleA(mod_name);
		if (!hModule)
			return nullptr;

		uint8_t* createInterfaceFn = reinterpret_cast<uint8_t*>(GetProcAddress(hModule, "CreateInterface"));
		int32_t jmpOffset = *reinterpret_cast<int32_t*>(createInterfaceFn + 0x05);
		uint8_t* real = reinterpret_cast<uint8_t*>((createInterfaceFn + 0x04) + jmpOffset + 5);

		InterfaceReg* interfaces = **reinterpret_cast<InterfaceReg***>(real + 0x06);

		for (auto curr = interfaces; curr != nullptr; curr = curr->next)
			if (_stricmp(interface_name, curr->name) == 0)
				return curr->create();

		return nullptr;
	}
}
	