#pragma once

#include "common.hpp"
#include "core/settings.hpp"

namespace theosis
{
	class IFeature
	{
	public:
		~IFeature() = default;

		virtual void on_render() {};
	};

	extern std::vector<std::shared_ptr<IFeature>> g_features;
	extern std::unique_ptr<Settings> g_settings;
}
