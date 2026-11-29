#include "Sandbox/Experiments/TriangleExperiment.h"

#include <imgui.h>

#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::TriangleExperiment::TriangleExperiment(const OpenSandbox::Core::SandboxContext& p_context) : AExperiment(p_context)
{
	const std::array<TriangleVertex, 3> vertices =
	{
		TriangleVertex{ glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f) },
		TriangleVertex{ glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) },
		TriangleVertex{ glm::vec3(0.0f, 0.5f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f) }
	};

	const std::array<uint32_t, 3> indices = { 0, 1, 2 };

	m_vertexBuffer.Allocate(sizeof(vertices));
	m_vertexBuffer.Upload(vertices.data());

	m_indexBuffer.Allocate(sizeof(indices));
	m_indexBuffer.Upload(indices.data());

	const std::array<OpenSandbox::Data::VertexAttribute, 2> layout =
	{
		OpenSandbox::Data::VertexAttribute{ OpenSandbox::Settings::EDataType::FLOAT, 3 },
		OpenSandbox::Data::VertexAttribute{ OpenSandbox::Settings::EDataType::FLOAT, 3 }
	};

	m_vertexArray.SetLayout(layout, m_vertexBuffer, m_indexBuffer);

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "Triangle/";

	m_shader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Triangle.vert");
	m_shader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Triangle.frag");
	m_shader.Compile();

	RegisterShader("Triangle", m_shader);
}

void Sandbox::Experiments::TriangleExperiment::OnUpdate(float p_deltaTime)
{
	m_time += p_deltaTime;
}

void Sandbox::Experiments::TriangleExperiment::OnRender()
{
	m_driver.Clear(true, true, true, m_clearColor);

	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Triangle");

	if (m_shader.IsValid())
	{
		m_shader.SetUniform("u_Time", m_time);
		m_shader.SetUniform("u_AspectRatio", m_window.GetAspectRatio());

		OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
		pipelineState.Culling = false;

		m_shader.Bind();
		m_driver.DrawIndexed(pipelineState, m_vertexArray, OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, 3);
		m_shader.Unbind();
	}
}

void Sandbox::Experiments::TriangleExperiment::OnRenderUI()
{
	ImGui::ColorEdit3("Clear color", &m_clearColor.x);
}
