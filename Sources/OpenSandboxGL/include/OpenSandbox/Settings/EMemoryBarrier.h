#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EMemoryBarrier : uint32_t
	{
		ALL                 = 0xFFFFFFFF,
		SHADER_IMAGE_ACCESS = 0x0020,
		SHADER_STORAGE      = 0x2000,
		TEXTURE_FETCH       = 0x0008,
		FRAMEBUFFER         = 0x0400,
		BUFFER_UPDATE       = 0x0200,
		COMMAND             = 0x0040
	};
}
