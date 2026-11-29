#include "Sandbox/Experiments/ComputeExperiment.h"

#include <OpenSandbox/Profiling/GPU/GPUProfilerScope.h>

Sandbox::Experiments::ComputeExperiment::ComputeExperiment(const OpenSandbox::Core::SandboxContext& p_context) :
AExperiment(p_context),
m_texture(m_window.GetSize().first, m_window.GetSize().second, OpenSandbox::Settings::EInternalFormat::RGBA8, false, "Plasma")
{
	const std::string shadersPath = std::string(SANDBOX_SHADERS_PATH) + "Compute/";

	m_computeShader.AddStage(OpenSandbox::Settings::EShaderType::COMPUTE, shadersPath + "Plasma.comp");
	m_computeShader.Compile();

	RegisterShader("Compute", m_computeShader);

	m_displayShader.AddStage(OpenSandbox::Settings::EShaderType::VERTEX, shadersPath + "Fullscreen.vert");
	m_displayShader.AddStage(OpenSandbox::Settings::EShaderType::FRAGMENT, shadersPath + "Fullscreen.frag");
	m_displayShader.Compile();

	RegisterShader("Display", m_displayShader);
}

void Sandbox::Experiments::ComputeExperiment::OnResize(uint32_t p_width, uint32_t p_height)
{
	m_texture.Resize(p_width, p_height);
}

void Sandbox::Experiments::ComputeExperiment::OnUpdate(float p_deltaTime)
{
	m_time += p_deltaTime;
}

void Sandbox::Experiments::ComputeExperiment::OnRender()
{
	m_driver.Clear(true, true, true);

	if (!m_computeShader.IsValid() || !m_displayShader.IsValid())
	{
		return;
	}

	m_gpuProfiler.BeginScope("Plasma compute");

	m_computeShader.SetUniform("u_Time", m_time);

	m_texture.BindAsImage(0, OpenSandbox::Settings::EImageAccess::WRITE_ONLY);

	m_computeShader.Bind();
	m_driver.DispatchCompute((m_texture.GetWidth() + LOCAL_GROUP_SIZE - 1) / LOCAL_GROUP_SIZE, (m_texture.GetHeight() + LOCAL_GROUP_SIZE - 1) / LOCAL_GROUP_SIZE, 1);
	m_driver.SetMemoryBarrier(OpenSandbox::Settings::EMemoryBarrier::TEXTURE_FETCH);
	m_computeShader.Unbind();

	m_gpuProfiler.EndScope();

	OpenSandbox::Profiling::GPUProfilerScope scope(m_gpuProfiler, "Display");

	OpenSandbox::Data::PipelineState pipelineState = m_driver.CreatePipelineState();
	pipelineState.Culling = false;
	pipelineState.DepthTest = false;

	m_texture.Bind(0);
	m_sampler.Bind(0);

	m_displayShader.Bind();
	m_driver.Draw(pipelineState, m_vertexArray, OpenSandbox::Settings::EPrimitiveMode::TRIANGLES, 3);
	m_displayShader.Unbind();

	m_sampler.Unbind(0);
	m_texture.Unbind(0);
}
