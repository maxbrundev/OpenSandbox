#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EPixelDataFormat : uint32_t
	{
		STENCIL_INDEX   = 0x1901,
		DEPTH_COMPONENT = 0x1902,
		RED             = 0x1903,
		GREEN           = 0x1904,
		BLUE            = 0x1905,
		ALPHA           = 0x1906,
		RGB             = 0x1907,
		BGR             = 0x80E0,
		RGBA            = 0x1908,
		BGRA            = 0x80E1
	};
}
