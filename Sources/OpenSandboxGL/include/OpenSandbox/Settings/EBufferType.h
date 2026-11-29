#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EBufferType : uint32_t
	{
		UNKNOWN            = 0,
		VERTEX             = 0x8892,
		INDEX              = 0x8893,
		UNIFORM            = 0x8A11,
		SHADER_STORAGE     = 0x90D2,
		DRAW_INDIRECT      = 0x8F3F,
		DISPATCH_INDIRECT  = 0x90EE,
		PARAMETER          = 0x80EE,
		ATOMIC_COUNTER     = 0x92C0,
		TRANSFORM_FEEDBACK = 0x8C8E,
		TEXTURE            = 0x8C2A,
		PIXEL_PACK         = 0x88EB,
		PIXEL_UNPACK       = 0x88EC,
		COPY_READ          = 0x8F36,
		COPY_WRITE         = 0x8F37,
		QUERY              = 0x9192
	};
}
