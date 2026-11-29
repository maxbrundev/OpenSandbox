#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class ERasterizationMode : uint32_t
	{
		FILL  = 0x1B02,
		LINE  = 0x1B01,
		POINT = 0x1B00
	};
}
