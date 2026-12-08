#include "netvars.hpp"

#include "sdk/classes/client_class.hpp"
#include "sdk/constants/dt_common.hpp"

#include <algorithm>
#include <ranges>

static std::vector<std::pair<std::string, uint32_t>> _offsets;

namespace netvars
{
	void walk_table(const char* network_name, sdk::RecvTable* table, uint32_t offset = 0)
	{
		for (int i = 0; i < table->m_nProps; ++i)
		{
			sdk::RecvProp* prop = &table->m_pProps[i];
			if (prop == nullptr)
				continue;
			
			if (_stricmp("baseclass", prop->m_pVarName) == 0 || std::isdigit(prop->m_pVarName[0]))
				continue;

			if (prop->m_RecvType == sdk::common::SendPropType::DPT_DataTable && prop->m_pDataTable)
				walk_table(network_name, prop->m_pDataTable, prop->m_Offset);

			auto fmt_name = std::format("{}->{}", network_name, prop->m_pVarName);
			_offsets.emplace_back(fmt_name, prop->m_Offset + offset);
		}
	}

	void get_netvars(sdk::IBaseClientDLL* client)
	{
		if (client == nullptr)
			return;

		_offsets.clear();

		for (auto curr = client->GetAllClasses(); curr; curr = curr->m_pNext)
			if (curr->m_pNetworkName && curr->m_pRecvTable)
				walk_table(curr->m_pNetworkName, curr->m_pRecvTable);
	
		std::ranges::sort(_offsets, {}, &std::pair<std::string, uint32_t>::first);
	}

	uint32_t get_offset(const char* name) 
	{
		const auto it = std::ranges::lower_bound(_offsets, name, {}, &std::pair<std::string, uint32_t>::first);
		if (it != _offsets.cend() && it->first == name)
			return it->second;

		LOG_WARN("Offset '{}' was not found.", name);
		return 0;
	}
}

