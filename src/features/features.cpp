#include "features.hpp"

#include "visuals/visuals.hpp"

namespace theosis
{
	std::vector<std::shared_ptr<IFeature>> g_features
	{
		features::visuals = std::make_shared<features::Visuals>()
	};

	std::unique_ptr<Settings> g_settings = std::make_unique<Settings>();
}
