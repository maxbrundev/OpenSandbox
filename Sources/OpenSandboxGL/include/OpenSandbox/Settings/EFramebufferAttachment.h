#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EFramebufferAttachment : uint32_t
	{
		COLOR         = 0x8CE0,
		DEPTH         = 0x8D00,
		STENCIL       = 0x8D20,
		DEPTH_STENCIL = 0x821A
	};
}
