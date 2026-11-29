#pragma once

#include <glm/vec4.hpp>

#include "OpenSandbox/Settings/ETextureFilteringMode.h"
#include "OpenSandbox/Settings/EWrapMode.h"

namespace OpenSandbox::Data
{
	struct SamplerDescriptor
	{
		OpenSandbox::Settings::ETextureFilteringMode MinFilter = OpenSandbox::Settings::ETextureFilteringMode::LINEAR;
		OpenSandbox::Settings::ETextureFilteringMode MagFilter = OpenSandbox::Settings::ETextureFilteringMode::LINEAR;
		OpenSandbox::Settings::EWrapMode WrapS = OpenSandbox::Settings::EWrapMode::CLAMP_TO_EDGE;
		OpenSandbox::Settings::EWrapMode WrapT = OpenSandbox::Settings::EWrapMode::CLAMP_TO_EDGE;
		OpenSandbox::Settings::EWrapMode WrapR = OpenSandbox::Settings::EWrapMode::CLAMP_TO_EDGE;
		glm::vec4 BorderColor = glm::vec4(0.0f);
		float MaxAnisotropy = 1.0f;
	};
}
