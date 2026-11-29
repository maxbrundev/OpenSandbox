#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EBlendingEquation : uint32_t
	{
		FUNC_ADD              = 0x8006,
		FUNC_SUBTRACT         = 0x800A,
		FUNC_REVERSE_SUBTRACT = 0x800B,
		MIN                   = 0x8007,
		MAX                   = 0x8008
	};
}
