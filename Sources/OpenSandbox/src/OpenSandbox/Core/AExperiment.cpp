#include "OpenSandbox/Core/AExperiment.h"

OpenSandbox::Core::AExperiment::AExperiment(const SandboxContext& p_context) :
m_window(p_context.Window),
m_driver(p_context.Driver),
m_gpuProfiler(p_context.GPUProfiler),
m_cpuProfiler(p_context.CPUProfiler),
m_clock(p_context.Clock)
{
}

void OpenSandbox::Core::AExperiment::OnResize(uint32_t p_width, uint32_t p_height)
{
}

void OpenSandbox::Core::AExperiment::OnFixedUpdate(float p_fixedDeltaTime)
{
}

void OpenSandbox::Core::AExperiment::OnUpdate(float p_deltaTime)
{
}

void OpenSandbox::Core::AExperiment::OnRenderUI()
{
}

void OpenSandbox::Core::AExperiment::RecompileShaders()
{
	for (const RegisteredShader& shader : m_shaders)
	{
		shader.second.get().RecompileIfChanged();
	}
}

const std::vector<OpenSandbox::Core::AExperiment::RegisteredShader>& OpenSandbox::Core::AExperiment::GetShaders() const
{
	return m_shaders;
}

void OpenSandbox::Core::AExperiment::RegisterShader(const std::string& p_name, Resources::Shader& p_shader)
{
	m_shaders.emplace_back(p_name, p_shader);
}
