#include "Sandbox/Experiments/DeferredReconstructionExperiment.h"

#include <cmath>
#include <random>

#include <imgui.h>

#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::DeferredReconstructionExperiment::DeferredReconstructionExperiment(const OpenSandbox::Core::SandboxContext& p_context) :
AExperiment(p_context),
m_sampler({ .MinFilter = OpenSandbox::Settings::ETextureFilteringMode::NEAREST, .MagFilter = OpenSandbox::Settings::ETextureFilteringMode::NEAREST }),
m_gBuffer("G-Buffer")
{
	m_cube = OpenSandbox::Resources::Primitives::CreateCube();
	m_plane = OpenSandbox::Resources::Primitives::CreatePlane(30.0f);

	m_objects.push_back({ m_plane.get(), glm::mat4(1.0f), glm::vec3(0.8f) });

	for (int32_t x = 0; x < CUBES_PER_SIDE; ++x)
	{
		for (int32_t z = 0; z < CUBES_PER_SIDE; ++z)
		{
			const float height = 0.6f + 0.5f * static_cast<float>((x * 3 + z * 5) % 4);
			const glm::vec3 position = glm::vec3(static_cast<float>(x - CUBES_PER_SIDE / 2) * 3.0f, height * 0.5f, static_cast<float>(z - CUBES_PER_SIDE / 2) * 3.0f);

			m_objects.push_back({ m_cube.get(), glm::scale(glm::translate(glm::mat4(1.0f), position), glm::vec3(1.0f, height, 1.0f)), glm::vec3(0.9f) });
		}
	}

	std::random_device randomDevice{};
	std::mt19937 engine{ randomDevice() };

	m_lights.resize(MAX_LIGHT_COUNT);

	for (Light& light : m_lights)
	{
		light.Position.x = std::uniform_real_distribution<float>{ -11.0f, 11.0f }(engine);
		light.Position.y = std::uniform_real_distribution<float>{ 0.5f, 2.5f }(engine);
		light.Position.z = std::uniform_real_distribution<float>{ -11.0f, 11.0f }(engine);
		light.Radius = std::uniform_real_distribution<float>{ 4.0f, 8.0f }(engine);
		light.Color.r = std::uniform_real_distribution<float>{ 0.1f, 1.0f }(engine);
		light.Color.g = std::uniform_real_distribution<float>{ 0.1f, 1.0f }(engine);
		light.Color.b = std::uniform_real_distribution<float>{ 0.1f, 1.0f }(engine);
		light.RotationSpeed = std::uniform_real_distribution<float>{ -0.8f, 0.8f }(engine);
	}

	m_lightBuffer.Allocate(m_lights.size() * sizeof(Light), OpenSandbox::Settings::EBufferUsage::DYNAMIC_DRAW);
	m_lightBuffer.Upload(m_lights.data());

	m_normal = CreateTarget(OpenSandbox::Settings::EInternalFormat::RGBA16F, "G-Buffer normal");
	m_albedo = CreateTarget(OpenSandbox::Settings::EInternalFormat::RGBA8, "G-Buffer albedo");
	m_depth = CreateTarget(OpenSandbox::Settings::EInternalFormat::DEPTH24, "G-Buffer depth");

	m_gBuffer.Attach(m_normal, OpenSandbox::Settings::EFramebufferAttachment::COLOR, 0);
	m_gBuffer.Attach(m_albedo, OpenSandbox::Settings::EFramebufferAttachment::COLOR, 1);
	m_gBuffer.Attach(m_depth, OpenSandbox::Settings::EFramebufferAttachment::DEPTH);
	m_gBuffer.Validate();
	m_gBuffer.SetTargetDrawBuffers(2);

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "DeferredReconstruction/";

	m_geometryShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Geometry.vert");
	m_geometryShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Geometry.frag");
	m_geometryShader.Compile();

	RegisterShader("Geometry", m_geometryShader);

	m_lightingShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Fullscreen.vert");
	m_lightingShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Lighting.frag");
	m_lightingShader.Compile();

	RegisterShader("Lighting", m_lightingShader);

	m_lightShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Light.vert");
	m_lightShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Light.frag");
	m_lightShader.Compile();

	RegisterShader("Light", m_lightShader);

	m_camera.SetTarget(glm::vec3(0.0f, 0.5f, 0.0f));
	m_camera.SetClippingPlanes(0.5f, 80.0f);
}

std::shared_ptr<OpenSandbox::Resources::Texture2D> Sandbox::Experiments::DeferredReconstructionExperiment::CreateTarget(OpenSandbox::Settings::EInternalFormat p_format, const std::string& p_debugName)
{
	const std::pair<uint32_t, uint32_t>& size = m_window.GetSize();

	return std::make_shared<OpenSandbox::Resources::Texture2D>(size.first, size.second, p_format, false, p_debugName);
}

void Sandbox::Experiments::DeferredReconstructionExperiment::OnResize(uint32_t p_width, uint32_t p_height)
{
	m_gBuffer.Resize(p_width, p_height);
}

void Sandbox::Experiments::DeferredReconstructionExperiment::OnUpdate(float p_deltaTime)
{
	m_time += p_deltaTime;

	m_camera.SetPosition(glm::vec3(std::cos(m_time * 0.15f) * 16.0f, 9.0f, std::sin(m_time * 0.15f) * 16.0f));

	for (Light& light : m_lights)
	{
		const float angle = light.RotationSpeed * p_deltaTime;
		const float x = light.Position.x;
		const float z = light.Position.z;

		light.Position.x = x * std::cos(angle) - z * std::sin(angle);
		light.Position.z = x * std::sin(angle) + z * std::cos(angle);
	}

	m_lightBuffer.Upload(m_lights.data());
}

void Sandbox::Experiments::DeferredReconstructionExperiment::OnRender()
{
	m_driver.Clear(true, true, true);

	if (!m_geometryShader.IsValid() || !m_lightingShader.IsValid() || !m_lightShader.IsValid())
	{
		return;
	}

	const glm::mat4 viewProjection = m_camera.GetViewProjectionMatrix(m_window.GetAspectRatio());

	DrawGeometry(viewProjection);
	DrawLighting(viewProjection);

	if (m_displayMode == 0)
	{
		DrawLights(viewProjection);
	}
}

void Sandbox::Experiments::DeferredReconstructionExperiment::DrawGeometry(const glm::mat4& p_viewProjection)
{
	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Geometry pass");

	m_gBuffer.Bind();

	m_driver.Clear(true, true, false);

	m_geometryShader.SetUniform("u_ViewProjection", p_viewProjection);

	m_geometryShader.Bind();

	for (const SceneObject& object : m_objects)
	{
		m_geometryShader.SetUniform("u_Model", object.Model);
		m_geometryShader.SetUniform("u_Color", object.Color);

		m_driver.DrawIndexed(m_driver.CreatePipelineState(), object.Mesh->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, object.Mesh->GetIndexCount());
	}

	m_geometryShader.Unbind();

	m_gBuffer.Unbind();
}

void Sandbox::Experiments::DeferredReconstructionExperiment::DrawLighting(const glm::mat4& p_viewProjection)
{
	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Lighting pass");

	m_lightingShader.SetUniform("u_InverseViewProjection", glm::inverse(p_viewProjection));
	m_lightingShader.SetUniform("u_LightCount", static_cast<uint32_t>(m_lightCount));
	m_lightingShader.SetUniform("u_DisplayMode", m_displayMode);

	OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
	pipelineState.Culling = false;
	pipelineState.DepthTest = false;

	m_lightBuffer.BindIndexed(0);

	m_normal->Bind(0);
	m_albedo->Bind(1);
	m_depth->Bind(2);

	m_sampler.Bind(0);
	m_sampler.Bind(1);
	m_sampler.Bind(2);

	m_lightingShader.Bind();
	m_driver.Draw(pipelineState, m_fullscreenVertexArray, OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, 3);
	m_lightingShader.Unbind();

	m_sampler.Unbind(2);
	m_sampler.Unbind(1);
	m_sampler.Unbind(0);

	m_depth->Unbind(2);
	m_albedo->Unbind(1);
	m_normal->Unbind(0);
}

void Sandbox::Experiments::DeferredReconstructionExperiment::DrawLights(const glm::mat4& p_viewProjection)
{
	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Lights");

	// Copy the G-buffer depth to the back buffer so the geometry hides the light cubes.
	// https://learnopengl.com/Advanced-Lighting/Deferred-Shading -> Combining deferred rendering with forward rendering
	const std::pair<uint32_t, uint32_t>& size = m_window.GetSize();

	m_gBuffer.BlitToBackBuffer(size.first, size.second, false, true);

	m_lightShader.SetUniform("u_ViewProjection", p_viewProjection);

	m_lightBuffer.BindIndexed(0);

	m_lightShader.Bind();
	m_driver.DrawIndexed(m_driver.CreatePipelineState(), m_cube->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, m_cube->GetIndexCount(), static_cast<uint32_t>(m_lightCount));
	m_lightShader.Unbind();
}

void Sandbox::Experiments::DeferredReconstructionExperiment::OnRenderUI()
{
	ImGui::SliderInt("Lights", &m_lightCount, 1, MAX_LIGHT_COUNT);
	ImGui::Combo("Display", &m_displayMode, "Final\0Normal\0Albedo\0Depth\0");
}
