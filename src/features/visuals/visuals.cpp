#include "visuals.hpp"

#include "renderer/renderer.hpp"

#include "sdk/sdk.hpp"
#include "sdk/constants/enums.hpp"
#include "sdk/classes/c_baseentity.hpp"
#include "sdk/classes/c_baseplayer.hpp"

namespace theosis::features
{
	void Visuals::on_render()
	{
		for (int i = 1; i < g_EntityList->GetMaxEntities(); ++i)
		{
			const auto entity = reinterpret_cast<sdk::C_BaseEntity*>(g_EntityList->GetClientEntity(i));
			if (entity == nullptr)
				continue;
			
			const auto networkable = entity->get_client_networkable();
			const auto client_class = networkable->get_client_class();

			switch (client_class->m_ClassID)
			{
			case sdk::ClassID::CINSPlayer:
				render_player(entity);
				break;
			}
		}
	}

	void Visuals::render_player(sdk::C_BaseEntity* entity)
	{
		if (entity == nullptr)
			return;

		utils::bbox box{ 0 };
		if (!utils::calc_bbox(entity, box))
			return;
	
		if (g_settings->visuals.boxEnabled)
			render_box(entity, box);

		if (g_settings->visuals.healthEnabled)
			render_health(entity, box);
	}

	void Visuals::render_box(sdk::C_BaseEntity* entity, utils::bbox& box)
	{
		auto drawlist = ImGui::GetBackgroundDrawList();

		auto localplr = reinterpret_cast<sdk::C_BasePlayer*>(g_EntityList->GetClientEntity(1));
		auto color = (entity->team() == localplr->team()) ? g_settings->visuals.friendlyBoxColor : g_settings->visuals.enemyBoxColor;

		drawlist->AddRect({ box.x + 1, box.y + 1 }, { box.w - 1, box.h - 1 }, IM_COL32(0, 0, 0, 255));
		drawlist->AddRect({ box.x, box.y }, { box.w, box.h }, color);
		drawlist->AddRect({ box.x - 1, box.y - 1 }, { box.w + 1, box.h + 1 }, IM_COL32(0, 0, 0, 255));
	}

	void Visuals::render_health(sdk::C_BaseEntity* entity, utils::bbox& box)
	{
		auto plr = static_cast<sdk::C_BasePlayer*>(entity);
		
		float h = fabs(box.h - box.y);
		float hp = (plr->health() / 100.f);
		float height = (h * hp);

		auto drawlist = ImGui::GetBackgroundDrawList();

		drawlist->AddRectFilled({ box.x - 8, box.y - 1 }, { box.x - 3, box.h + 1}, IM_COL32(0, 0, 0, 255));
		drawlist->AddRectFilled({ box.x - 7, box.h - height }, { box.x - 4, box.h }, IM_COL32(0, 255, 0, 255));
	}

	void Visuals::render_name(sdk::C_BaseEntity* entity, utils::bbox& box)
	{

	}

	std::shared_ptr<Visuals> visuals;
}
