#include "OpenSandbox/Profiling/GPU/GPUProfilerScope.h"

OpenSandbox::Profiling::GPUProfilerScope::GPUProfilerScope(GPUProfiler& p_profiler, std::string_view p_name) : m_profiler(p_profiler)
{
	m_profiler.BeginScope(p_name);
}

OpenSandbox::Profiling::GPUProfilerScope::~GPUProfilerScope()
{
	m_profiler.EndScope();
}
