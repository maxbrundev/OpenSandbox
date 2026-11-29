#pragma once

#include <memory>

#include "OpenSandbox/Resources/Mesh.h"

namespace OpenSandbox::Resources
{
	class Primitives
	{
	public:
		Primitives() = delete;

		static std::unique_ptr<Mesh> CreateCube();
		static std::unique_ptr<Mesh> CreatePlane(float p_size = 1.0f);
	};
}
