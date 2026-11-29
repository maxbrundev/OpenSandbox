#pragma once

#include <string>

#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Resources/Shader.h>
#include <OpenSandbox/Resources/Sampler.h>
#include <OpenSandbox/Resources/Texture2D.h>
#include <OpenSandbox/Buffers/VertexArray.h>

namespace Sandbox::Experiments
{
	class ComputeExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		ComputeExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnResize(uint32_t p_width, uint32_t p_height) override;
		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;

	private:
		static constexpr uint32_t LOCAL_GROUP_SIZE = 8;

		OpenSandbox::Resources::Texture2D m_texture;
		OpenSandbox::Resources::Sampler m_sampler;
		OpenSandbox::Buffers::VertexArray m_vertexArray;
		OpenSandbox::Resources::Shader m_computeShader;
		OpenSandbox::Resources::Shader m_displayShader;

		float m_time = 0.0f;
	};
}
