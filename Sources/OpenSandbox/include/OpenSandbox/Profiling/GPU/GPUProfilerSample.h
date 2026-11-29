#pragma once

#include <cstdint>
#include <string>

namespace OpenSandbox::Profiling
{
	struct GPUProfilerSample
	{
		std::string Name;
		float Percentage = 0.0f;
		uint32_t Depth = 0;
		float Milliseconds = 0.0f;
		float AverageMilliseconds = 0.0f;
		float AverageCalls = 0.0f;
	};
}
