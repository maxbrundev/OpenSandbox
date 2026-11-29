#pragma once

#include <any>
#include <string>

#include "OpenSandbox/Settings/EUniformType.h"

namespace OpenSandbox::Data
{
	struct UniformInfo
	{
		OpenSandbox::Settings::EUniformType Type;
		std::string Name;
		std::any DefaultValue;
	};
}
