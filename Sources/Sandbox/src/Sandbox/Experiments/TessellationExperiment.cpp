#include "Sandbox/Experiments/TessellationExperiment.h"

#include <cmath>

#include <imgui.h>

#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::TessellationExperiment::TessellationExperiment(const OpenSandbox::Core::SandboxContext& p_context) : AExperiment(p_context)
{
	CreatePatches();

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "Tessellation/";

	m_shader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Terrain.vert");
	m_shader.AddStage(OpenSandbox::Settings::EShaderType::TESSELLATION_CONTROL, shadersPath + "Terrain.tesc");
	m_shader.AddStage(OpenSandbox::Settings::EShaderType::TESSELLATION_EVALUATION, shadersPath + "Terrain.tese");
	m_shader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Terrain.frag");
	m_shader.Compile();

	RegisterShader("Tessellation", m_shader);

	m_camera.SetTarget(glm::vec3(0.0f));

	m_driver.SetPatchVertices(VERTICES_PER_PATCH);
}

void Sandbox::Experiments::TessellationExperiment::CreatePatches()
{
	const uint32_t verticesPerSide = PATCHES_PER_SIDE + 1;
	const float patchSize = TERRAIN_SIZE / static_cast<float>(PATCHES_PER_SIDE);

	std::vector<OpenSandbox::Geometry::Vertex> vertices;
	std::vector<uint32_t> indices;

	for (uint32_t z = 0; z < verticesPerSide; ++z)
	{
		for (uint32_t x = 0; x < verticesPerSide; ++x)
		{
			const glm::vec3 position = glm::vec3(static_cast<float>(x) * patchSize - TERRAIN_SIZE * 0.5f, 0.0f, static_cast<float>(z) * patchSize - TERRAIN_SIZE * 0.5f);
			const glm::vec2 texCoords = glm::vec2(static_cast<float>(x), static_cast<float>(z)) / static_cast<float>(PATCHES_PER_SIDE);

			vertices.push_back({ position, glm::vec3(0.0f, 1.0f, 0.0f), texCoords });
		}
	}

	for (uint32_t z = 0; z < PATCHES_PER_SIDE; ++z)
	{
		for (uint32_t x = 0; x < PATCHES_PER_SIDE; ++x)
		{
			const uint32_t first = z * verticesPerSide + x;

			indices.push_back(first);
			indices.push_back(first + 1);
			indices.push_back(first + verticesPerSide + 1);
			indices.push_back(first + verticesPerSide);
		}
	}

	m_patches = std::make_unique<OpenSandbox::Resources::Mesh>(vertices, indices);
}

void Sandbox::Experiments::TessellationExperiment::OnUpdate(float p_deltaTime)
{
	m_time += p_deltaTime;

	m_camera.SetPosition(glm::vec3(std::cos(m_time * 0.15f) * 22.0f, 10.0f, std::sin(m_time * 0.15f) * 22.0f));
}

void Sandbox::Experiments::TessellationExperiment::OnRender()
{
	m_driver.Clear(true, true, true, glm::vec4(0.08f, 0.09f, 0.11f, 1.0f));

	if (!m_shader.IsValid())
	{
		return;
	}

	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Terrain");

	m_shader.SetUniform("u_ViewProjection", m_camera.GetViewProjectionMatrix(m_window.GetAspectRatio()));
	m_shader.SetUniform("u_CameraPosition", m_camera.GetPosition());
	m_shader.SetUniform("u_Time", m_time);
	m_shader.SetUniform("u_IsWireframe", m_isWireframe);

	OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
	pipelineState.Culling = false;
	pipelineState.RasterizationMode = m_isWireframe ? OpenSandbox::Settings::ERasterizationMode::LINE : OpenSandbox::Settings::ERasterizationMode::FILL;

	m_shader.Bind();
	m_driver.DrawIndexed(pipelineState, m_patches->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::PATCHES, m_patches->GetIndexCount());
	m_shader.Unbind();
}

void Sandbox::Experiments::TessellationExperiment::OnRenderUI()
{
	ImGui::Checkbox("Wireframe", &m_isWireframe);
}
