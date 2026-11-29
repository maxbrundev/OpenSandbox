#include "OpenSandbox/Profiling/CPU/CPUProfilerScope.h"

OpenSandbox::Profiling::CPUProfilerScope::CPUProfilerScope(CPUProfiler& p_profiler, std::string_view p_name) : m_profiler(p_profiler)
{
	m_profiler.BeginScope(p_name);
}

OpenSandbox::Profiling::CPUProfilerScope::~CPUProfilerScope()
{
	m_profiler.EndScope();
}
