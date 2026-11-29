#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <OpenSandbox/Resources/Mesh.h>

namespace Sandbox
{
	struct SceneObject
	{
		const OpenSandbox::Resources::Mesh* Mesh = nullptr;
		glm::mat4 Model = glm::mat4(1.0f);
		glm::vec3 Color = glm::vec3(1.0f);
	};
}
