#include "Sandbox/Experiments/ParticleExperiment.h"

#include <random>
#include <string>
#include <vector>

#include <imgui.h>

Sandbox::Experiments::ParticleExperiment::ParticleExperiment(const OpenSandbox::Core::SandboxContext& p_context) : 
AExperiment(p_context)
{
	m_driver.SetProgramPointSize(true);

	m_camera.SetPosition(glm::vec3(0.0f, 0.0f, 3.0f));

	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "Particle/";

	m_computeShader.AddStage(OpenSandbox::Settings::EShaderType::COMPUTE, shadersPath + "Particle.comp");
	m_computeShader.Compile();

	RegisterShader("Compute", m_computeShader);

	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Scene.vert");
	m_sceneShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Scene.frag");
	m_sceneShader.Compile();

	RegisterShader("Scene", m_sceneShader);

	std::vector<Particle> particles;
	particles.reserve(PARTICLE_COUNT);

	std::random_device randomDevice{};
	std::mt19937 engine{ randomDevice() };


	for (int i = 0; i < PARTICLE_COUNT; ++i)
	{
		particles.emplace_back();
	}

	for (auto& particle : particles)
	{
		particle.Position.x = std::uniform_real_distribution<float>{ -3.0f, 3.0f }(engine);
		particle.Position.y = std::uniform_real_distribution<float>{ -1.7f, 1.7f }(engine);
		particle.Position.z = std::uniform_real_distribution<float>{ -1.5f, 1.5f }(engine);
		particle.Velocity.x = std::uniform_real_distribution<float>{ -0.5f, 0.5f }(engine);
		particle.Velocity.y = std::uniform_real_distribution<float>{ -0.5f, 0.5f }(engine);
		particle.Velocity.z = std::uniform_real_distribution<float>{ -0.5f, 0.5f }(engine);
	}

	m_objectBuffer.Allocate(particles.size() * sizeof(Particle));
	m_objectBuffer.Upload(particles.data());
}

Sandbox::Experiments::ParticleExperiment::~ParticleExperiment()
{
	m_driver.SetProgramPointSize(false);
}

void Sandbox::Experiments::ParticleExperiment::OnRender()
{
	m_driver.Clear(true, true, true);

	if (!m_computeShader.IsValid() || !m_sceneShader.IsValid())
	{
		return;
	}

	const glm::mat4 viewProjection = m_camera.GetViewProjectionMatrix(m_window.GetAspectRatio());

	m_objectBuffer.BindIndexed(0);

	OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
	pipelineState.Culling = false;
	pipelineState.Culling = false;

	m_sceneShader.SetUniform("u_ViewProjection", viewProjection);

	m_sceneShader.Bind();
	m_driver.Draw(pipelineState, m_vertexArray, OpenSandbox::Settings::EPrimitiveMode::POINTS, PARTICLE_COUNT, 1);
	m_sceneShader.Unbind();
}

void Sandbox::Experiments::ParticleExperiment::OnRenderUI()
{
	ImGui::Text("Particles: %u", PARTICLE_COUNT);
}

void Sandbox::Experiments::ParticleExperiment::OnFixedUpdate(float p_fixedDeltaTime)
{
	if (!m_computeShader.IsValid())
	{
		return;
	}

	m_gpuProfiler.BeginScope("Compute");

	m_computeShader.SetUniform("u_ObjectCount", PARTICLE_COUNT);
	m_computeShader.SetUniform("u_FixedDeltaTime", p_fixedDeltaTime);
	m_objectBuffer.BindIndexed(0);

	m_computeShader.Bind();
	m_driver.DispatchCompute((PARTICLE_COUNT + LOCAL_GROUP_SIZE - 1) / LOCAL_GROUP_SIZE, 1, 1);
	m_driver.SetMemoryBarrier(OpenSandbox::Settings::EMemoryBarrier::ALL);
	m_computeShader.Unbind();

	m_gpuProfiler.EndScope();
}
