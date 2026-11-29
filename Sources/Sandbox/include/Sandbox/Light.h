#pragma once

#include <glm/vec3.hpp>

namespace Sandbox
{
	// std430: a vec3 is aligned like a vec4, the float after it fills the padding.
	struct Light
	{
		glm::vec3 Position;
		float Radius;
		glm::vec3 Color;
		float RotationSpeed;
	};
}
