#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class ECullFace : uint32_t
	{
		BACK           = 0x0405,
		FRONT          = 0x0404,
		FRONT_AND_BACK = 0x0408
	};
}
