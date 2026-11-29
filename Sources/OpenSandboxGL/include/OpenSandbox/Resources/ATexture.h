#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include "OpenSandbox/Settings/EImageAccess.h"
#include "OpenSandbox/Settings/EInternalFormat.h"

namespace OpenSandbox::Resources
{
	class ATexture
	{
	public:
		virtual ~ATexture();

		ATexture(const ATexture& p_other) = delete;
		ATexture& operator=(const ATexture& p_other) = delete;

		void Bind(uint32_t p_slot = 0) const;
		void Unbind(uint32_t p_slot = 0) const;

		void BindAsImage(uint32_t p_unit, OpenSandbox::Settings::EImageAccess p_access, uint32_t p_level = 0) const;

		void GenerateMipmaps() const;

		uint32_t GetID() const;
		uint32_t GetMipLevels() const;
		OpenSandbox::Settings::EInternalFormat GetInternalFormat() const;
		const std::string& GetDebugName() const;

	protected:
		ATexture(uint32_t p_target, OpenSandbox::Settings::EInternalFormat p_format, bool p_isLayered, std::string_view p_debugName);

		void Create();
		void Destroy();

		static uint32_t ComputeMipLevels(uint32_t p_width, uint32_t p_height, uint32_t p_depth = 1);

	protected:
		uint32_t m_id = 0;
		uint32_t m_mipLevels = 1;

	private:
		const uint32_t m_target;
		const OpenSandbox::Settings::EInternalFormat m_format;
		const bool m_isLayered;
		const std::string m_debugName;
	};
}
