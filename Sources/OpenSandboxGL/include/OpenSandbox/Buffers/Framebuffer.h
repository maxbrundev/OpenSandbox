#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

#include "OpenSandbox/Buffers/Renderbuffer.h"
#include "OpenSandbox/Resources/ATexture.h"
#include "OpenSandbox/Resources/Texture2D.h"
#include "OpenSandbox/Settings/EFramebufferAttachment.h"

namespace OpenSandbox::Buffers
{
	class Framebuffer final
	{
	public:
		Framebuffer(std::string_view p_debugName = std::string_view{});
		~Framebuffer();

		Framebuffer(const Framebuffer& p_other) = delete;
		Framebuffer& operator=(const Framebuffer& p_other) = delete;

		void Bind() const;
		void Unbind() const;

		void Attach(std::shared_ptr<OpenSandbox::Resources::Texture2D> p_texture, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index = 0);
		void Attach(std::shared_ptr<Renderbuffer> p_renderbuffer, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index = 0);
		void AttachLayer(std::shared_ptr<OpenSandbox::Resources::ATexture> p_texture, uint32_t p_layer, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index = 0);

		bool Validate();
		bool IsValid() const;

		void Resize(uint32_t p_width, uint32_t p_height);

		std::shared_ptr<OpenSandbox::Resources::Texture2D> GetTexture(OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index = 0) const;
		std::shared_ptr<Renderbuffer> GetRenderbuffer(OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index = 0) const;

		void SetTargetDrawBuffer(uint32_t p_index);
		void SetTargetDrawBuffers(uint32_t p_count);
		void DisableDrawBuffer();
		void SetTargetReadBuffer(uint32_t p_index);
		void DisableReadBuffer();

		void BlitToBackBuffer(uint32_t p_backBufferWidth, uint32_t p_backBufferHeight, bool p_colorBuffer = true, bool p_depthBuffer = false) const;
		void BlitFromBackBuffer(uint32_t p_backBufferWidth, uint32_t p_backBufferHeight, bool p_colorBuffer = true, bool p_depthBuffer = false) const;
		void BlitTo(const Framebuffer& p_destination, bool p_colorBuffer = true, bool p_depthBuffer = false) const;

		uint32_t GetID() const;
		std::pair<uint32_t, uint32_t> GetSize(OpenSandbox::Settings::EFramebufferAttachment p_attachment = OpenSandbox::Settings::EFramebufferAttachment::COLOR) const;
		const std::string& GetDebugName() const;

	private:
		uint32_t m_id = 0;
		bool m_isValidated = false;

		const std::string m_debugName;

		std::unordered_map<uint32_t, std::shared_ptr<OpenSandbox::Resources::Texture2D>> m_textures;
		std::unordered_map<uint32_t, std::shared_ptr<Renderbuffer>> m_renderbuffers;
		std::unordered_map<uint32_t, std::shared_ptr<OpenSandbox::Resources::ATexture>> m_layers;
	};
}
