#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace OpenSandbox::Profiling
{
	struct CPUProfilerReport final
	{
		struct ScopeReport final
		{
			std::string Name;
			double Duration = 0.0;
			double Percentage = 0.0;
			uint64_t Calls = 0;
			uint32_t Depth = 0;
		};

		double ElapsedTime = 0.0;
		uint32_t ElapsedFrames = 0;
		std::vector<std::string> WorkingThreadNames;
		std::vector<ScopeReport> ScopeReports;
	};
}
