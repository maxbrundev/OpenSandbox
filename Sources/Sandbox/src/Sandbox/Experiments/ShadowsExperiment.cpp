#include "Sandbox/Experiments/ShadowsExperiment.h"

#include <cmath>

#include <imgui.h>

#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::ShadowsExperiment::ShadowsExperiment(const OpenSandbox::Core::SandboxContext& p_context) :
AExperiment(p_context),
m_shadowSampler({
	.MinFilter = OpenSandbox::Settings::ETextureFilteringMode::NEAREST,
	.MagFilter = OpenSandbox::Settings::ETextureFilteringMode::NEAREST,
	.WrapS = OpenSandbox::Settings::EWrapMode::CLAMP_TO_BORDER,
	.WrapT = OpenSandbox::Settings::EWrapMode::CLAMP_TO_BORDER,
	.BorderColor = glm::vec4(1.0f)
}),
m_shadowFramebuffer("Shadow map")
{
	m_cube = OpenSandbox::Resources::Primitives::CreateCube();
	m_plane = OpenSandbox::Resources::Primitives::CreatePlane(24.0f);

	m_objects.push_back({ m_plane.get(), glm::mat4(1.0f), glm::vec3(0.85f, 0.80f, 0.70f) });

	AddCube(glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(2.0f), glm::vec3(0.33f, 0.53f, 0.64f));
	AddCube(glm::vec3(-4.0f, 0.5f, 2.0f), glm::vec3(1.0f), glm::vec3(1.0f, 0.69f, 0.41f));
	AddCube(glm::vec3(3.5f, 2.0f, -2.5f), glm::vec3(1.0f, 4.0f, 1.0f), glm::vec3(0.75f, 0.35f, 0.35f));
	AddCube(glm::vec3(2.0f, 0.25f, 4.0f), glm::vec3(3.0f, 0.5f, 1.0f), glm::vec3(0.45f, 0.65f, 0.45f));

	// Border color at depth 1: no shadow outside the shadow map.
	m_shadowMap = std::make_shared<OpenSandbox::Resources::Texture2D>(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE, OpenSandbox::Settings::EInternalFormat::DEPTH24, false, "Shadow map");

	m_shadowFramebuffer.Attach(m_shadowMap, OpenSandbox::Settings::EFramebufferAttachment::DEPTH);
	m_shadowFramebuffer.Validate();
	m_shadowFramebuffer.DisableDrawBuffer();
	m_shadowFramebuffer.DisableReadBuffer();

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "Shadows/";

	m_depthShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Depth.vert");
	m_depthShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Depth.frag");
	m_depthShader.Compile();

	RegisterShader("Depth", m_depthShader);

	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Scene.vert");
	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Scene.frag");
	m_sceneShader.Compile();

	RegisterShader("Scene", m_sceneShader);

	m_camera.SetPosition(glm::vec3(9.0f, 8.0f, 12.0f));
	m_camera.SetTarget(glm::vec3(0.0f, 1.0f, 0.0f));
}

void Sandbox::Experiments::ShadowsExperiment::AddCube(const glm::vec3& p_position, const glm::vec3& p_scale, const glm::vec3& p_color)
{
	const glm::mat4 model = glm::scale(glm::translate(glm::mat4(1.0f), p_position), p_scale);

	m_objects.push_back({ m_cube.get(), model, p_color });
}

void Sandbox::Experiments::ShadowsExperiment::OnUpdate(float p_deltaTime)
{
	m_lightAngle += p_deltaTime * m_lightSpeed;
}

void Sandbox::Experiments::ShadowsExperiment::OnRender()
{
	m_driver.Clear(true, true, true, glm::vec4(0.55f, 0.70f, 0.85f, 1.0f));

	if (!m_depthShader.IsValid() || !m_sceneShader.IsValid())
	{
		return;
	}

	const glm::vec3 lightDirection = glm::normalize(glm::vec3(std::cos(m_lightAngle), -1.2f, std::sin(m_lightAngle)));

	const glm::mat4 lightView = glm::lookAt(-lightDirection * 20.0f, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	const glm::mat4 lightProjection = glm::ortho(-14.0f, 14.0f, -14.0f, 14.0f, 1.0f, 45.0f);
	const glm::mat4 lightViewProjection = lightProjection * lightView;

	DrawShadowMap(lightViewProjection);
	DrawScene(lightViewProjection, lightDirection);
}

void Sandbox::Experiments::ShadowsExperiment::DrawShadowMap(const glm::mat4& p_lightViewProjection)
{
	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Shadow map");

	m_shadowFramebuffer.Bind();

	m_driver.SetViewport(0, 0, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
	m_driver.Clear(false, true, false);

	// Polygon offset instead of a bias in the shader: Factor follows the slope, Units is constant, Clamp limits the total (peter panning).
	// https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping -> Shadow acne
	OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
	pipelineState.PolygonOffsetFill = m_usePolygonOffset;
	pipelineState.PolygonOffsetFactor = m_polygonOffsetFactor;
	pipelineState.PolygonOffsetUnits = m_polygonOffsetUnits;
	pipelineState.PolygonOffsetClamp = m_useClamp ? m_polygonOffsetClamp : 0.0f;

	m_depthShader.SetUniform("u_LightViewProjection", p_lightViewProjection);

	m_depthShader.Bind();

	for (const SceneObject& object : m_objects)
	{
		m_depthShader.SetUniform("u_Model", object.Model);

		m_driver.DrawIndexed(pipelineState, object.Mesh->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, object.Mesh->GetIndexCount());
	}

	m_depthShader.Unbind();

	m_shadowFramebuffer.Unbind();
}

void Sandbox::Experiments::ShadowsExperiment::DrawScene(const glm::mat4& p_lightViewProjection, const glm::vec3& p_lightDirection)
{
	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Scene");

	const std::pair<uint32_t, uint32_t>& size = m_window.GetSize();

	m_driver.SetViewport(0, 0, size.first, size.second);

	m_sceneShader.SetUniform("u_ViewProjection", m_camera.GetViewProjectionMatrix(m_window.GetAspectRatio()));
	m_sceneShader.SetUniform("u_LightViewProjection", p_lightViewProjection);
	m_sceneShader.SetUniform("u_LightDirection", p_lightDirection);

	m_shadowMap->Bind(0);
	m_shadowSampler.Bind(0);

	m_sceneShader.Bind();

	for (const SceneObject& object : m_objects)
	{
		m_sceneShader.SetUniform("u_Model", object.Model);
		m_sceneShader.SetUniform("u_Color", object.Color);

		m_driver.DrawIndexed(m_driver.CreatePipelineState(), object.Mesh->GetVertexArray(), OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, object.Mesh->GetIndexCount());
	}

	m_sceneShader.Unbind();

	m_shadowSampler.Unbind(0);
	m_shadowMap->Unbind(0);
}

void Sandbox::Experiments::ShadowsExperiment::OnRenderUI()
{
	ImGui::Checkbox("Polygon offset", &m_usePolygonOffset);
	ImGui::SliderFloat("Factor", &m_polygonOffsetFactor, 0.0f, 16.0f);
	ImGui::SliderFloat("Units", &m_polygonOffsetUnits, 0.0f, 16.0f);
	ImGui::Checkbox("Clamp", &m_useClamp);
	ImGui::SliderFloat("Clamp value", &m_polygonOffsetClamp, 0.0f, 0.01f, "%.4f");
	ImGui::Separator();
	ImGui::SliderFloat("Light speed", &m_lightSpeed, 0.0f, 2.0f);
	ImGui::Separator();
	ImGui::Image(static_cast<ImTextureID>(m_shadowMap->GetID()), ImVec2(256.0f, 256.0f), ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
}
