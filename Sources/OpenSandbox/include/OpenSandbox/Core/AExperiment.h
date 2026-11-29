#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "OpenSandbox/Core/SandboxContext.h"
#include "OpenSandbox/Resources/Shader.h"

namespace OpenSandbox::Core
{
	class AExperiment
	{
	public:
		using RegisteredShader = std::pair<std::string, std::reference_wrapper<Resources::Shader>>;

		AExperiment(const SandboxContext& p_context);
		virtual ~AExperiment() = default;

		AExperiment(const AExperiment& p_other) = delete;
		AExperiment& operator=(const AExperiment& p_other) = delete;

		virtual void OnResize(uint32_t p_width, uint32_t p_height);
		virtual void OnFixedUpdate(float p_fixedDeltaTime);
		virtual void OnUpdate(float p_deltaTime);
		virtual void OnRender() = 0;
		virtual void OnRenderUI();

		void RecompileShaders();

		const std::vector<RegisteredShader>& GetShaders() const;

	protected:
		void RegisterShader(const std::string& p_name, Resources::Shader& p_shader);

	protected:
		Windowing::Window& m_window;
		Context::Driver& m_driver;
		Profiling::GPUProfiler& m_gpuProfiler;
		Profiling::CPUProfiler& m_cpuProfiler;
		const Time::Clock& m_clock;

	private:
		std::vector<RegisteredShader> m_shaders;
	};
}
