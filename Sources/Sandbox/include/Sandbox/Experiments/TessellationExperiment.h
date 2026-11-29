#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Entities/Camera.h>
#include <OpenSandbox/Geometry/Vertex.h>
#include <OpenSandbox/Resources/Mesh.h>
#include <OpenSandbox/Resources/Shader.h>

namespace Sandbox::Experiments
{
	class TessellationExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		TessellationExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		void CreatePatches();

	private:
		static constexpr uint32_t PATCHES_PER_SIDE = 8;
		static constexpr uint32_t VERTICES_PER_PATCH = 4;
		static constexpr float TERRAIN_SIZE = 24.0f;

		std::unique_ptr<OpenSandbox::Resources::Mesh> m_patches;

		OpenSandbox::Resources::Shader m_shader;

		OpenSandbox::Entities::Camera m_camera;

		float m_time = 0.0f;

		bool m_isWireframe = true;
	};
}
