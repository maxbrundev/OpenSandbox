#pragma once

#include <string_view>

#include "OpenSandbox/Profiling/CPU/CPUProfiler.h"

namespace OpenSandbox::Profiling
{
	class CPUProfilerScope final
	{
	public:
		CPUProfilerScope(CPUProfiler& p_profiler, std::string_view p_name);
		~CPUProfilerScope();

		CPUProfilerScope(const CPUProfilerScope& p_other) = delete;
		CPUProfilerScope& operator=(const CPUProfilerScope& p_other) = delete;

	private:
		CPUProfiler& m_profiler;
	};
}
