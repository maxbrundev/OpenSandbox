#include "OpenSandbox/Core/AApplication.h"

#include <algorithm>

#include "OpenSandbox/Debug/Logger.h"
#include "OpenSandbox/Profiling/CPU/CPUProfilerScope.h"

OpenSandbox::Core::AApplication::AApplication(const Windowing::Settings::WindowSettings& p_windowSettings) :
m_window(p_windowSettings),
m_driver(Settings::DriverSettings{ .DebugMode = p_windowSettings.DebugContext }),
m_uiManager(m_window),
m_gpuProfiler(m_driver)
{
	m_cpuProfiler.SetThreadName(std::this_thread::get_id(), "Main Thread");
}

void OpenSandbox::Core::AApplication::Run()
{
	m_lastSize = m_window.GetSize();

	// PollEvents blocks while the window is resized on Windows, keep drawing from the refresh callback.
	// https://www.glfw.org/docs/latest/window_guide.html#window_refresh
	m_window.SetRefreshCallback([this]()
	{
		PreUpdate();
		Update(m_clock.GetDeltaTime());
		PostUpdate();
	});

	while (IsRunning())
	{
		m_window.PollEvents();

		PreUpdate();
		Update(m_clock.GetDeltaTime());
		PostUpdate();
	}

	m_window.SetRefreshCallback(nullptr);
}

bool OpenSandbox::Core::AApplication::IsRunning() const
{
	return !m_window.ShouldClose();
}

void OpenSandbox::Core::AApplication::PreUpdate()
{
	m_clock.Update();

	m_cpuProfiler.Update();
	m_cpuProfiler.BeginScope("Frame");

	const std::pair<uint32_t, uint32_t> size = m_window.GetSize();

	if (size != m_lastSize)
	{
		m_lastSize = size;

		OnResize(size.first, size.second);
	}

	m_driver.SetViewport(0, 0, size.first, size.second);
}

void OpenSandbox::Core::AApplication::Update(float p_deltaTime)
{
	m_gpuProfiler.BeginFrame();

	{
		Profiling::CPUProfilerScope scope(m_cpuProfiler, "Fixed update");

		// Fixed time step, capped to avoid the spiral of death.
		// https://gafferongames.com/post/fix_your_timestep/
		m_fixedUpdateAccumulator = std::min(m_fixedUpdateAccumulator + m_clock.GetUnclampedDeltaTime(), MAX_FIXED_UPDATE_TIME);

		m_gpuProfiler.BeginScope("Fixed update");

		while (m_fixedUpdateAccumulator >= m_fixedDeltaTime)
		{
			OnFixedUpdate(m_fixedDeltaTime);

			m_fixedUpdateAccumulator -= m_fixedDeltaTime;
		}

		m_gpuProfiler.EndScope();
	}

	{
		Profiling::CPUProfilerScope scope(m_cpuProfiler, "Update");

		OnUpdate(p_deltaTime);
	}

	{
		Profiling::CPUProfilerScope scope(m_cpuProfiler, "Render");

		m_gpuProfiler.BeginScope("Render");
		OnRender();
		m_gpuProfiler.EndScope();
	}

	{
		Profiling::CPUProfilerScope scope(m_cpuProfiler, "UI");

		m_gpuProfiler.BeginScope("UI");
		m_uiManager.BeginFrame();
		OnRenderUI();

		if (m_showProfiler)
		{
			m_profilerPanel.Draw(m_cpuProfiler, m_gpuProfiler, m_driver, m_clock);
		}

		m_uiManager.EndFrame();
		m_gpuProfiler.EndScope();
	}

	m_gpuProfiler.EndFrame();
}

void OpenSandbox::Core::AApplication::PostUpdate()
{
	{
		Profiling::CPUProfilerScope scope(m_cpuProfiler, "Swap buffers");

		m_window.SwapBuffers();
	}

	m_driver.OnFrameCompleted();

	m_cpuProfiler.EndScope();
}

void OpenSandbox::Core::AApplication::OnResize(uint32_t p_width, uint32_t p_height)
{
}

void OpenSandbox::Core::AApplication::OnFixedUpdate(float p_fixedDeltaTime)
{
}

void OpenSandbox::Core::AApplication::OnUpdate(float p_deltaTime)
{
}

void OpenSandbox::Core::AApplication::OnRenderUI()
{
}
