#pragma once

#include <cstdint>

namespace OpenSandbox::Data
{
	struct BufferMemoryRange
	{
		uint64_t Offset = 0;
		uint64_t Size = 0;
	};
}
