#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EShaderType : uint32_t
	{
		VERTEX                  = 0x8B31,
		FRAGMENT                = 0x8B30,
		GEOMETRY                = 0x8DD9,
		TESSELLATION_CONTROL    = 0x8E88,
		TESSELLATION_EVALUATION = 0x8E87,
		COMPUTE                 = 0x91B9
	};
}
