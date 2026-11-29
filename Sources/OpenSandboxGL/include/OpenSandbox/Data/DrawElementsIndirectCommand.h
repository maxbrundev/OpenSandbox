#pragma once

#include <cstdint>

namespace OpenSandbox::Data
{
	struct DrawElementsIndirectCommand
	{
		uint32_t Count = 0;
		uint32_t InstanceCount = 1;
		uint32_t FirstIndex = 0;
		int32_t BaseVertex = 0;
		uint32_t BaseInstance = 0;
	};
}
