#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EWrapMode : uint32_t
	{
		REPEAT               = 0x2901,
		CLAMP_TO_EDGE        = 0x812F,
		CLAMP_TO_BORDER      = 0x812D,
		MIRRORED_REPEAT      = 0x8370,
		MIRROR_CLAMP_TO_EDGE = 0x8743
	};
}
