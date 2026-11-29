#pragma once

#include "OpenSandbox/Context/Driver.h"
#include "OpenSandbox/Profiling/CPU/CPUProfiler.h"
#include "OpenSandbox/Profiling/GPU/GPUProfiler.h"
#include "OpenSandbox/Time/Clock.h"
#include "OpenSandbox/Windowing/Window.h"

namespace OpenSandbox::Core
{
	struct SandboxContext
	{
		Windowing::Window& Window;
		Context::Driver& Driver;
		Profiling::GPUProfiler& GPUProfiler;
		Profiling::CPUProfiler& CPUProfiler;
		const Time::Clock& Clock;
	};
}
