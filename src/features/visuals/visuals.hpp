#pragma once

#include "features/features.hpp"
#include "utils/math.hpp"

namespace theosis::features
{
	class Visuals : public theosis::IFeature
	{
	public:

		void on_render() override;

	private:
		void render_player(sdk::C_BaseEntity* entity);
		void render_box(sdk::C_BaseEntity* entity, utils::bbox& box);
		void render_health(sdk::C_BaseEntity* entity, utils::bbox& box);
		void render_name(sdk::C_BaseEntity* entity, utils::bbox& box);
	};

	extern std::shared_ptr<Visuals> visuals;
}
