#pragma once

#include <cstdint>
#include <span>

#include "OpenSandbox/Settings/EDataType.h"

namespace OpenSandbox::Data
{
	struct VertexAttribute
	{
		OpenSandbox::Settings::EDataType Type = OpenSandbox::Settings::EDataType::FLOAT;
		uint8_t Count = 4;
		bool IsNormalized = false;
	};

	using VertexAttributeLayout = std::span<const VertexAttribute>;
}
