#pragma once

#include <array>
#include <cstdint>

#include "OpenSandbox/Context/Driver.h"
#include "OpenSandbox/Profiling/CPU/CPUProfiler.h"
#include "OpenSandbox/Profiling/CPU/CPUProfilerReport.h"
#include "OpenSandbox/Profiling/GPU/GPUProfiler.h"
#include "OpenSandbox/Time/Clock.h"

namespace OpenSandbox::UI::Panels
{
	class ProfilerPanel final
	{
	public:
		void Draw(Profiling::CPUProfiler& p_cpuProfiler, Profiling::GPUProfiler& p_gpuProfiler, const Context::Driver& p_driver, const Time::Clock& p_clock);

	private:
		void DrawGPU(Profiling::GPUProfiler& p_gpuProfiler);
		void DrawCPU(Profiling::CPUProfiler& p_cpuProfiler);

	private:
		static constexpr float PANEL_WIDTH = 440.0f;
		static constexpr float PANEL_HEIGHT = 580.0f;
		static constexpr float PANEL_MARGIN = 20.0f;
		static constexpr float GRAPH_HEIGHT = 60.0f;
		static constexpr float GRAPH_MIN_SCALE = 16.67f;
		static constexpr float DEPTH_INDENT = 14.0f;
		static constexpr float CPU_REPORT_PERIOD = 0.5f;
		static constexpr uint32_t GPU_FRAME_HISTORY_SIZE = 120;

		Profiling::CPUProfilerReport m_cpuReport;

		std::array<float, GPU_FRAME_HISTORY_SIZE> m_gpuFrameHistory{};

		uint32_t m_gpuFrameHistoryOffset = 0;

		float m_cpuReportTimer = 0.0f;

		bool m_isPaused = false;
	};
}
