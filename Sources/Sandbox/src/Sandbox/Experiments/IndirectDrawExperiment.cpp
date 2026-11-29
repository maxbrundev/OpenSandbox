#include "Sandbox/Experiments/IndirectDrawExperiment.h"

#include <cmath>

#include <imgui.h>

#include <OpenSandbox/Profiling/CPU/CPUProfilerScope.h>
#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::IndirectDrawExperiment::IndirectDrawExperiment(const OpenSandbox::Core::SandboxContext& p_context) : AExperiment(p_context)
{
	m_cube = OpenSandbox::Resources::Primitives::CreateCube();

	std::vector<glm::vec4> objects;
	objects.reserve(OBJECT_COUNT);

	const float offset = static_cast<float>(GRID_SIZE - 1) * GRID_SPACING * 0.5f;

	for (int32_t x = 0; x < GRID_SIZE; ++x)
	{
		for (int32_t y = 0; y < GRID_SIZE; ++y)
		{
			for (int32_t z = 0; z < GRID_SIZE; ++z)
			{
				const glm::vec3 position = glm::vec3(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)) * GRID_SPACING - offset;

				objects.emplace_back(position, 1.0f);
			}
		}
	}

	m_objectBuffer.Allocate(objects.size() * sizeof(glm::vec4));
	m_objectBuffer.Upload(objects.data());

	m_commandBuffer.Allocate(OBJECT_COUNT * sizeof(OpenSandbox::Data::DrawElementsIndirectCommand), OpenSandbox::Settings::EBufferUsage::DYNAMIC_DRAW);
	m_countBuffer.AllocatePersistent(sizeof(uint32_t), true);

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "IndirectDraw/";

	m_cullingShader.AddStage(OpenSandbox::Settings::EShaderType::COMPUTE, shadersPath + "Cull.comp");
	m_cullingShader.Compile();

	RegisterShader("Culling", m_cullingShader);

	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Scene.vert");
	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Scene.frag");
	m_sceneShader.Compile();

	RegisterShader("Scene", m_sceneShader);

	m_camera.SetClippingPlanes(0.1f, 120.0f);
}

void Sandbox::Experiments::IndirectDrawExperiment::OnUpdate(float p_deltaTime)
{
	m_cameraAngle += p_deltaTime * m_cameraSpeed;

	m_camera.SetPosition(glm::vec3(std::cos(m_cameraAngle), 0.35f, std::sin(m_cameraAngle)) * m_cameraDistance);
}

void Sandbox::Experiments::IndirectDrawExperiment::OnRender()
{
	m_driver.Clear(true, true, true, glm::vec4(0.08f, 0.09f, 0.11f, 1.0f));

	if (!m_cullingShader.IsValid() || !m_sceneShader.IsValid())
	{
		return;
	}

	const glm::mat4 viewProjection = m_camera.GetViewProjectionMatrix(m_window.GetAspectRatio());

	if (!m_isCullingFrozen)
	{
		m_cullingViewProjection = viewProjection;
	}

	m_cpuProfiler.BeginScope("Culling");
	m_gpuProfiler.BeginScope("Culling");

	// Read through the mapped pointer: no wait, the value is from an earlier frame.
	m_visibleCount = *static_cast<const uint32_t*>(m_countBuffer.GetMappedData());

	// Reset with a command and not through the mapped pointer, so it runs in order on the GPU.
	m_countBuffer.Clear();

	m_cullingShader.SetUniform("u_CullingViewProjection", m_cullingViewProjection);
	m_cullingShader.SetUniform("u_ObjectCount", OBJECT_COUNT);
	m_cullingShader.SetUniform("u_IndexCount", m_cube->GetIndexCount());

	m_objectBuffer.BindIndexed(0);
	m_commandBuffer.BindIndexed(OpenSandbox::Settings::EBufferType::SHADER_STORAGE, 1);
	m_countBuffer.BindIndexed(OpenSandbox::Settings::EBufferType::SHADER_STORAGE, 2);

	m_cullingShader.Bind();
	m_driver.DispatchCompute((OBJECT_COUNT + CULLING_GROUP_SIZE - 1) / CULLING_GROUP_SIZE, 1, 1);
	m_driver.SetMemoryBarrier(OpenSandbox::Settings::EMemoryBarrier::ALL);
	m_cullingShader.Unbind();

	m_gpuProfiler.EndScope();
	m_cpuProfiler.EndScope();

	OpenSandbox::Profiling::CPUProfilerScope cpuScope(m_cpuProfiler, "Multi draw indirect count");
	OpenSandbox::Profiling::GPUProfilerScope gpuScope(m_gpuProfiler, "Multi draw indirect count");

	m_sceneShader.SetUniform("u_ViewProjection", viewProjection);

	m_sceneShader.Bind();
	m_driver.MultiDrawIndexedIndirectCount(m_driver.CreatePipelineState(), m_cube->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, m_commandBuffer, m_countBuffer, OBJECT_COUNT);
	m_sceneShader.Unbind();
}

void Sandbox::Experiments::IndirectDrawExperiment::OnRenderUI()
{
	ImGui::Text("Objects: %u", OBJECT_COUNT);
	ImGui::Text("Drawn (previous frame): %u", m_visibleCount);
	ImGui::Separator();
	ImGui::Checkbox("Freeze culling frustum", &m_isCullingFrozen);
	ImGui::SliderFloat("Camera speed", &m_cameraSpeed, 0.0f, 2.0f);
	ImGui::SliderFloat("Camera distance", &m_cameraDistance, 5.0f, 80.0f);
}
