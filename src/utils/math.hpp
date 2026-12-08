#pragma once

#include "sdk/misc/vectors.hpp"
#include "sdk/misc/matrix.hpp"
#include "sdk/classes/c_baseentity.hpp"

namespace utils
{
	struct bbox
	{
		float x, y;
		float w, h;
	};

	bool w2s(const sdk::vec3& origin, sdk::vec2& screen);
	bool calc_bbox(sdk::C_BaseEntity* entity, bbox& box);
}
