#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EImageAccess : uint32_t
	{
		READ_ONLY  = 0x88B8,
		WRITE_ONLY = 0x88B9,
		READ_WRITE = 0x88BA
	};
}
