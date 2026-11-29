#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EPrimitiveMode : uint32_t
	{
		LINES                    = 1,
		POINTS                   = 0,
		TRIANGLES                = 0x0004,
		TRIANGLE_STRIP           = 0x0005,
		LINE_LOOP                = 0x0002,
		LINE_STRIP               = 0x0003,
		TRIANGLE_FAN             = 0x0006,
		LINES_ADJACENCY          = 0x000A,
		LINE_STRIP_ADJACENCY     = 0x000B,
		TRIANGLES_ADJACENCY      = 0x000C,
		TRIANGLE_STRIP_ADJACENCY = 0x000D,
		PATCHES                  = 0x000E
	};
}
