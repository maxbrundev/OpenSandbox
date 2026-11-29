#pragma once

#include <array>
#include <string>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Resources/Shader.h>
#include <OpenSandbox/Buffers/IndexBuffer.h>
#include <OpenSandbox/Buffers/VertexArray.h>
#include <OpenSandbox/Buffers/VertexBuffer.h>

namespace Sandbox::Experiments
{
	struct TriangleVertex
	{
		glm::vec3 Position;
		glm::vec3 Color;
	};

	class TriangleExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		TriangleExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		OpenSandbox::Buffers::VertexBuffer m_vertexBuffer;
		OpenSandbox::Buffers::IndexBuffer m_indexBuffer;
		OpenSandbox::Buffers::VertexArray m_vertexArray;
		OpenSandbox::Resources::Shader m_shader;

		glm::vec4 m_clearColor = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);

		float m_time = 0.0f;
	};
}
