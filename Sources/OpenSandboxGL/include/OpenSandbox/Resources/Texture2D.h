#pragma once

#include "OpenSandbox/Resources/ATexture.h"
#include "OpenSandbox/Settings/EPixelFormat.h"
#include "OpenSandbox/Settings/EPixelType.h"

namespace OpenSandbox::Resources
{
	class Texture2D final : public ATexture
	{
	public:
		Texture2D(uint32_t p_width, uint32_t p_height, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps = false, std::string_view p_debugName = std::string_view{});

		void Upload(const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type);

		void Resize(uint32_t p_width, uint32_t p_height);

		uint32_t GetWidth() const;
		uint32_t GetHeight() const;

	private:
		void Allocate();

	private:
		uint32_t m_width;
		uint32_t m_height;

		const bool m_useMipmaps;
	};
}
