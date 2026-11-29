#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EPixelFormat : uint32_t
	{
		DEPTH_COMPONENT = 0x1902,
		RGBA            = 0x1908,
		RED             = 0x1903,
		RG              = 0x8227,
		RGB             = 0x1907,
		DEPTH_STENCIL   = 0x84F9,
		BGR             = 0x80E0,
		BGRA            = 0x80E1,
		RED_INTEGER     = 0x8D94,
		RG_INTEGER      = 0x8228,
		RGB_INTEGER     = 0x8D98,
		RGBA_INTEGER    = 0x8D99,
		STENCIL_INDEX   = 0x1901
	};
}
