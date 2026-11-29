#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EOperation : uint32_t
	{
		ZERO           = 0,
		KEEP           = 0x1E00,
		REPLACE        = 0x1E01,
		INCREMENT      = 0x1E02,
		INCREMENT_WRAP = 0x8507,
		DECREMENT      = 0x1E03,
		DECREMENT_WRAP = 0x8508,
		INVERT         = 0x150A
	};
}
