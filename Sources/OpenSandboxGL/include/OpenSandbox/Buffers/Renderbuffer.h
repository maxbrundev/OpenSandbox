#pragma once

#include <cstdint>

#include "OpenSandbox/Settings/EInternalFormat.h"

namespace OpenSandbox::Buffers
{
	class Renderbuffer final
	{
	public:
		Renderbuffer();
		~Renderbuffer();

		Renderbuffer(const Renderbuffer& p_other) = delete;
		Renderbuffer& operator=(const Renderbuffer& p_other) = delete;

		void Bind() const;
		void Unbind() const;

		uint32_t GetID() const;

		void Allocate(uint16_t p_width, uint16_t p_height, OpenSandbox::Settings::EInternalFormat p_format, uint8_t p_samples = 0);

		bool IsValid() const;

		void Resize(uint16_t p_width, uint16_t p_height);

		uint16_t GetWidth() const;
		uint16_t GetHeight() const;
		uint8_t GetSamples() const;

	private:
		uint32_t m_id = 0;
		uint16_t m_width = 0;
		uint16_t m_height = 0;
		uint8_t m_samples = 0;
		bool m_isAllocated = false;
		OpenSandbox::Settings::EInternalFormat m_format = OpenSandbox::Settings::EInternalFormat::RGBA8;
	};
}
