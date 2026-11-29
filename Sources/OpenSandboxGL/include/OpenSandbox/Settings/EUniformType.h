#pragma once

#include <cstdint>

namespace OpenSandbox::Settings
{
	enum class EUniformType : uint32_t
	{
		INT          = 0x1404,
		FLOAT        = 0x1406,
		VEC2         = 0x8B50,
		VEC3         = 0x8B51,
		VEC4         = 0x8B52,
		MAT2         = 0x8B5A,
		MAT3         = 0x8B5B,
		MAT4         = 0x8B5C,
		SAMPLER_2D   = 0x8B5E,
		SAMPLER_CUBE = 0x8B60,
		BOOL         = 0x8B56,
		UNSIGNED_INT = 0x1405
	};
}
