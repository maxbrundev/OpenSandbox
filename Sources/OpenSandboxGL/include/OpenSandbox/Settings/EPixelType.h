#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EPixelType : uint32_t
	{
		FLOAT             = 0x1406,
		UNSIGNED_BYTE     = 0x1401,
		HALF_FLOAT        = 0x140B,
		UNSIGNED_INT_24_8 = 0x84FA,
		BYTE              = 0x1400,
		SHORT             = 0x1402,
		UNSIGNED_SHORT    = 0x1403,
		INT               = 0x1404,
		UNSIGNED_INT      = 0x1405
	};
}
