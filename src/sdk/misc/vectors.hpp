#pragma once

namespace sdk
{
	struct vec2 { float x, y; };

	struct vec3 
	{ 
		float x, y, z;

		vec3 operator+(const vec3& other)
		{
			return { x + other.x, y + other.y, z + other.z };
		}
	};

	struct vec4 { float x, y, z, w; };
}
