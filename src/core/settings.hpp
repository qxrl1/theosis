#pragma once

#include "imgui.h"

namespace theosis
{
	class Settings final
	{
	public:
		struct Visuals
		{
			bool enabled		{ true };
			bool healthEnabled	{ true };
			bool boxEnabled		{ true };
			bool linesEnabled	{ true };

			ImColor enemyBoxColor	{ 255,0,0 };
			ImColor friendlyBoxColor{ 0,255,0 };
		} visuals;
	};
}
