#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EFrontFace : uint32_t
	{
		CCW = 0x0901,
		CW  = 0x0900
	};
}
