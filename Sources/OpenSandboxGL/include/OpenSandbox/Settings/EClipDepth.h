#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EClipDepth : uint32_t
	{
		NEGATIVE_ONE_TO_ONE = 0x935E,
		ZERO_TO_ONE         = 0x935F
	};
}
