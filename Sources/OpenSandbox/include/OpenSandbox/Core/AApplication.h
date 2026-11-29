#pragma once

#include <cstdint>
#include <utility>

#include "OpenSandbox/Context/Driver.h"
#include "OpenSandbox/Profiling/CPU/CPUProfiler.h"
#include "OpenSandbox/Profiling/GPU/GPUProfiler.h"
#include "OpenSandbox/Time/Clock.h"
#include "OpenSandbox/UI/Panels/ProfilerPanel.h"
#include "OpenSandbox/UI/UIManager.h"
#include "OpenSandbox/Windowing/Window.h"

namespace OpenSandbox::Core
{
	class AApplication
	{
	public:
		AApplication(const Windowing::Settings::WindowSettings& p_windowSettings);
		virtual ~AApplication() = default;

		AApplication(const AApplication& p_other) = delete;
		AApplication& operator=(const AApplication& p_other) = delete;

		void Run();
		bool IsRunning() const;

	protected:
		virtual void OnResize(uint32_t p_width, uint32_t p_height);
		virtual void OnFixedUpdate(float p_fixedDeltaTime);
		virtual void OnUpdate(float p_deltaTime);
		virtual void OnRender() = 0;
		virtual void OnRenderUI();

	protected:
		Windowing::Window m_window;
		Context::Driver m_driver;
		UI::UIManager m_uiManager;
		Profiling::GPUProfiler m_gpuProfiler;
		Profiling::CPUProfiler m_cpuProfiler;
		Time::Clock m_clock;
		UI::Panels::ProfilerPanel m_profilerPanel;

		float m_fixedDeltaTime = 1.0f / 60.0f;

		bool m_showProfiler = true;

	private:
		void PreUpdate();
		void Update(float p_deltaTime);
		void PostUpdate();

	private:
		static constexpr float MAX_FIXED_UPDATE_TIME = 0.25f;

		std::pair<uint32_t, uint32_t> m_lastSize;

		float m_fixedUpdateAccumulator = 0.0f;
	};
}
