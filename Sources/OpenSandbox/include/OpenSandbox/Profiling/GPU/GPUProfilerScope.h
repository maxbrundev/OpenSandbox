#pragma once

#include <string_view>

#include "OpenSandbox/Profiling/GPU/GPUProfiler.h"

namespace OpenSandbox::Profiling
{
	class GPUProfilerScope final
	{
	public:
		GPUProfilerScope(GPUProfiler& p_profiler, std::string_view p_name);
		~GPUProfilerScope();

		GPUProfilerScope(const GPUProfilerScope& p_other) = delete;
		GPUProfilerScope& operator=(const GPUProfilerScope& p_other) = delete;

	private:
		GPUProfiler& m_profiler;
	};
}
