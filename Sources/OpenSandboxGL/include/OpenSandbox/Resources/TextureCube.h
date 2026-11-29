#pragma once

#include "OpenSandbox/Resources/ATexture.h"
#include "OpenSandbox/Settings/ECubeFace.h"
#include "OpenSandbox/Settings/EPixelFormat.h"
#include "OpenSandbox/Settings/EPixelType.h"

namespace OpenSandbox::Resources
{
	class TextureCube final : public ATexture
	{
	public:
		TextureCube(uint32_t p_size, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps = false, std::string_view p_debugName = std::string_view{});

		void UploadFace(OpenSandbox::Settings::ECubeFace p_face, const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type);

		uint32_t GetSize() const;

	private:
		const uint32_t m_size;
	};
}
