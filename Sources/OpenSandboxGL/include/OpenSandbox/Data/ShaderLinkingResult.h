#pragma once

#include <string>

namespace OpenSandbox::Data
{
	struct ShaderLinkingResult
	{
		const bool Success;
		const std::string Log;
	};
}
