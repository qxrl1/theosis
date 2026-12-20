#include "menu.hpp"
#include "renderer/renderer.hpp"

#include "sdk/sdk.hpp"
#include "sdk/classes/c_baseentity.hpp"
#include "sdk/classes/c_baseplayer.hpp"
#include "sdk/constants/enums.hpp"

#include "features/features.hpp"

#include "lua/lua.hpp"

static bool entity_menu = false;
static sdk::ClientClass* selected_client = nullptr;

namespace theosis
{
	Menu::Menu() {}

	static void show_entity_menu();
	static void entity_menu_client_classes();
	static void entity_menu_entities();

	void Menu::render()
	{
		if (entity_menu) show_entity_menu();

		ImGui::ShowDemoWindow();

		ImGui::SetNextWindowSizeConstraints(m_size, ImGui::GetIO().DisplaySize);
		ImGui::Begin("theosis v0.1");
		{
			if (ImGui::Button("Entities")) entity_menu = !entity_menu;
			
			ImGui::SeparatorText("Visuals");
			ImGui::Checkbox("Esp", &g_settings->visuals.enabled);
			ImGui::Checkbox("Box", &g_settings->visuals.boxEnabled);
			ImGui::Checkbox("Health", &g_settings->visuals.healthEnabled);

			ImGui::SeparatorText("Lua");
			static char buffer[1024];
			ImGui::InputTextMultiline("##editor", buffer, sizeof(buffer), ImVec2(ImGui::GetWindowSize().x - 20, 120));

			if (ImGui::Button("execute"))
			{
				g_lua->execute_str(buffer);
			}
		}
		ImGui::End();
	}

	static void show_entity_menu()
	{
		ImGui::SetNextWindowSize({ 740, 370 }, ImGuiCond_Once);
		ImGui::Begin("Entity Menu");
		{
			const auto currSize = ImGui::GetWindowSize();
			static sdk::ClientClass* selected_client = nullptr;

			if (ImGui::BeginTabBar("##entity_menu_tab"))
			{
				if (ImGui::BeginTabItem("Client Classes"))
				{
					entity_menu_client_classes();
					ImGui::EndTabItem();
				}

				if (ImGui::BeginTabItem("Entities"))
				{
					entity_menu_entities();
					ImGui::EndTabItem();
				}

				ImGui::EndTabBar();
			}
		}
		ImGui::End();
	}

	static void entity_menu_client_classes()
	{
		const auto currSize = ImGui::GetWindowSize();

		if (ImGui::BeginListBox("##d", { currSize.x / 2, currSize.y - 40 }))
		{
			auto clientclass = g_BaseClient->GetAllClasses();
			static bool is_selected = false;

			for (auto curr = clientclass; curr; curr = curr->m_pNext)
			{
				if (ImGui::Selectable(curr->m_pNetworkName, is_selected))
					selected_client = curr;
			}
			ImGui::EndListBox();
		}

		ImGui::SameLine();

		ImGui::BeginGroup();
		{
			if (selected_client)
			{
				ImGui::Text("Network Name: %s", selected_client->m_pNetworkName);

				auto recvTable = selected_client->m_pRecvTable;

				ImGui::Text("Net Table Name: %s", recvTable->m_pNetTableName);
				if (ImGui::BeginListBox("##s"))
				{
					for (int i = 0; i < recvTable->m_nProps; ++i)
					{
						sdk::RecvProp* prop = &recvTable->m_pProps[i];
						ImGui::Text("Var Name: %s | Offset: 0x%x", prop->m_pVarName, prop->m_Offset);
					}

					ImGui::EndListBox();
				}
			}
		}
		ImGui::EndGroup();
	}

	static void entity_menu_entities()
	{
		const auto currSize = ImGui::GetWindowSize();

		static sdk::C_BaseEntity* current_entity = nullptr;
		static sdk::ClientClass* current_client = nullptr;

		if (ImGui::BeginListBox("##entities_listbox", { currSize.x / 2, currSize.y - 40 }))
		{
			static bool is_selected = false;

			for (int i = 0; i < g_EntityList->GetHighestEntityIndex(); ++i)
			{
				const auto entity = reinterpret_cast<sdk::C_BaseEntity*>(g_EntityList->GetClientEntity(i));
				if (entity == nullptr)
					continue;

				const auto networkable = entity->get_client_networkable();
				if (networkable == nullptr)
					continue;

				const auto client_class = networkable->get_client_class();
				if (client_class == nullptr)
					continue;
				
				ImGui::PushID(i);
				if (ImGui::Selectable(client_class->m_pNetworkName, is_selected)) {
					current_entity = entity;
					current_client = client_class;
				}
				ImGui::PopID();
			}

			ImGui::EndListBox();
		}

		ImGui::SameLine();

		ImGui::BeginGroup();
		{
			if (current_client && current_entity)
			{
				ImGui::Text(current_client->m_pNetworkName);
				ImGui::Text("Class Id: %d", current_client->m_ClassID);
				ImGui::Text("Address: 0x%x", reinterpret_cast<uint32_t>(current_entity));

				auto origin = current_entity->get_origin();
				ImGui::Text("Origin: %f, %f, %f", origin.x, origin.y, origin.z);

				if (current_client->m_ClassID == sdk::ClassID::CINSPlayer)
				{
					auto player = reinterpret_cast<sdk::C_BasePlayer*>(current_entity);

					ImGui::SeparatorText("Player");
					ImGui::Text("Health: %d", player->health());
				}

				if (ImGui::BeginListBox("##entity123", { (currSize.x / 2) - 40, 120 }))
				{
					sdk::RecvTable* recvTable = current_client->m_pRecvTable;

					for (int i = 0; i < recvTable->m_nProps; ++i)
					{
						sdk::RecvProp* prop = &recvTable->m_pProps[i];
						
						ImGui::Text("%s = 0x%x", prop->m_pVarName, prop->m_Offset);
					}

					ImGui::EndListBox();
				}
			}
		}
		ImGui::EndGroup();
	}
}