#pragma once

#include <cstdint>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <OpenSandbox/Buffers/ShaderStorageBuffer.h>
#include <OpenSandbox/Buffers/VertexArray.h>
#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Entities/Camera.h>
#include <OpenSandbox/Resources/Shader.h>

namespace Sandbox::Experiments
{
	struct Particle
	{
		glm::vec4 Position;
		glm::vec4 Velocity;
	};

	class ParticleExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		ParticleExperiment(const OpenSandbox::Core::SandboxContext& p_context);
		~ParticleExperiment();

		void OnRender() override;
		void OnRenderUI() override;
		void OnFixedUpdate(float p_fixedDeltaTime) override;

	private:
		static constexpr uint32_t PARTICLE_COUNT = 100000;
		static constexpr uint32_t LOCAL_GROUP_SIZE = 64;

		OpenSandbox::Buffers::VertexArray m_vertexArray;

		OpenSandbox::Buffers::ShaderStorageBuffer m_objectBuffer;

		OpenSandbox::Resources::Shader m_computeShader;
		OpenSandbox::Resources::Shader m_sceneShader;

		OpenSandbox::Entities::Camera m_camera;
	};
}
