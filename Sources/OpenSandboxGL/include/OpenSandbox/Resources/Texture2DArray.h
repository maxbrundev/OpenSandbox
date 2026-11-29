#pragma once

#include "OpenSandbox/Resources/ATexture.h"
#include "OpenSandbox/Settings/EPixelFormat.h"
#include "OpenSandbox/Settings/EPixelType.h"

namespace OpenSandbox::Resources
{
	class Texture2DArray final : public ATexture
	{
	public:
		Texture2DArray(uint32_t p_width, uint32_t p_height, uint32_t p_layers, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps = false, std::string_view p_debugName = std::string_view{});

		void UploadLayer(uint32_t p_layer, const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type);

		uint32_t GetWidth() const;
		uint32_t GetHeight() const;
		uint32_t GetLayers() const;

	private:
		const uint32_t m_width;
		const uint32_t m_height;
		const uint32_t m_layers;
	};
}
