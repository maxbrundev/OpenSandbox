#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <OpenSandbox/Buffers/Buffer.h>
#include <OpenSandbox/Buffers/ShaderStorageBuffer.h>
#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Data/DrawElementsIndirectCommand.h>
#include <OpenSandbox/Entities/Camera.h>
#include <OpenSandbox/Resources/Mesh.h>
#include <OpenSandbox/Resources/Primitives.h>
#include <OpenSandbox/Resources/Shader.h>

namespace Sandbox::Experiments
{
	class IndirectDrawExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		IndirectDrawExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		static constexpr int32_t GRID_SIZE = 16;
		static constexpr float GRID_SPACING = 2.5f;
		static constexpr uint32_t OBJECT_COUNT = GRID_SIZE * GRID_SIZE * GRID_SIZE;
		static constexpr uint32_t CULLING_GROUP_SIZE = 64;

		std::unique_ptr<OpenSandbox::Resources::Mesh> m_cube;

		OpenSandbox::Buffers::ShaderStorageBuffer m_objectBuffer;
		OpenSandbox::Buffers::Buffer m_commandBuffer;
		OpenSandbox::Buffers::Buffer m_countBuffer;

		OpenSandbox::Resources::Shader m_cullingShader;
		OpenSandbox::Resources::Shader m_sceneShader;

		OpenSandbox::Entities::Camera m_camera;

		glm::mat4 m_cullingViewProjection = glm::mat4(1.0f);

		float m_cameraAngle = 0.0f;
		float m_cameraSpeed = 0.25f;
		float m_cameraDistance = 45.0f;

		uint32_t m_visibleCount = 0;

		bool m_isCullingFrozen = false;
	};
}
