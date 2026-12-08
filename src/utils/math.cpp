#include "math.hpp"
#include "sdk/sdk.hpp"

#include <limits>
#include <cmath>

namespace utils
{
	bool w2s(const sdk::vec3& origin, sdk::vec2& screen)
	{
		auto matrix = &g_EngineClient->WorldToScreenMatrix();
		if (matrix == nullptr)
			return false;

		sdk::vec4 coords{ 0 };
		coords.x = origin.x * matrix->_11 + origin.y * matrix->_12 + origin.z * matrix->_13 + matrix->_14;
		coords.y = origin.x * matrix->_21 + origin.y * matrix->_22 + origin.z * matrix->_23 + matrix->_24;
		coords.z = origin.x * matrix->_31 + origin.y * matrix->_32 + origin.z * matrix->_33 + matrix->_34;
		coords.w = origin.x * matrix->_41 + origin.y * matrix->_42 + origin.z * matrix->_43 + matrix->_44;

		if (coords.w < 0.1f)
			return false;

		sdk::vec2 ndc{ 0 };
		ndc.x = coords.x / coords.w;
		ndc.y = coords.y / coords.w;

		int width, height;
		g_EngineClient->GetScreenSize(width, height);

		screen.x = (width / 2.f) + (ndc.x * width) / 2.f;
		screen.y = (height / 2.f) - (ndc.y * height) / 2.f;

		return true;
	}

	bool calc_bbox(sdk::C_BaseEntity* entity, bbox& box)
	{
		if (entity == nullptr || g_EngineClient == nullptr) 
			return false;

		auto collision = entity->get_collision();
		if (collision == nullptr) 
			return false;

		sdk::vec3 origin = entity->get_origin();

		sdk::vec3 mins = origin + sdk::vec3{ -17, -17, 0 };
		sdk::vec3 maxs = origin + sdk::vec3{ 17,17,75 };

		box.x = box.y = std::numeric_limits<float>::max();
		box.w = box.h = -std::numeric_limits<float>::max();

		for (int i{ 0 }; i < 8; i++) {
			const sdk::vec3 point{
				.x = i & 1 ? maxs.x : mins.x,
				.y = i & 2 ? maxs.y : mins.y,
				.z = i & 4 ? maxs.z : mins.z
			};

			sdk::vec2 screen{};
			if (!w2s(point, screen))
				return false;

			box.x = std::min(box.x, screen.x);
			box.y = std::min(box.y, screen.y);
			box.w = std::max(box.w, screen.x);
			box.h = std::max(box.h, screen.y);
		}

		return true;
	}
}
