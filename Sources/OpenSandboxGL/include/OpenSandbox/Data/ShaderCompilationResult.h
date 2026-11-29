#pragma once

#include <string>

namespace OpenSandbox::Data
{
	struct ShaderCompilationResult
	{
		bool Success = false;
		std::string Log;
	};
}
