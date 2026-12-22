#include <vector>

#include <glad/glad.h>

#include "OpenSandbox/Buffers/Framebuffer.h"
#include "OpenSandbox/Debug/Assertion.h"

namespace
{
	uint32_t GetAttachmentPoint(OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index)
	{
		return static_cast<uint32_t>(p_attachment) + p_index;
	}
}

OpenSandbox::Buffers::Framebuffer::Framebuffer(std::string_view p_debugName) : m_debugName(p_debugName)
{
	glCreateFramebuffers(1, &m_id);

	if (!m_debugName.empty())
	{
		glObjectLabel(GL_FRAMEBUFFER, m_id, static_cast<GLsizei>(m_debugName.size()), m_debugName.data());
	}
}

OpenSandbox::Buffers::Framebuffer::~Framebuffer()
{
	if (m_id != 0)
	{
		glDeleteFramebuffers(1, &m_id);
	}
}

void OpenSandbox::Buffers::Framebuffer::Bind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, m_id);
}

void OpenSandbox::Buffers::Framebuffer::Unbind() const
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void OpenSandbox::Buffers::Framebuffer::Attach(std::shared_ptr<OpenSandbox::Resources::Texture2D> p_texture, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index)
{
	OPENSANDBOX_ASSERT(p_texture != nullptr, "Cannot attach a null texture to a framebuffer");

	const uint32_t attachmentPoint = GetAttachmentPoint(p_attachment, p_index);

	glNamedFramebufferTexture(m_id, attachmentPoint, p_texture->GetID(), 0);

	m_textures[attachmentPoint] = std::move(p_texture);
	m_isValidated = false;
}

void OpenSandbox::Buffers::Framebuffer::Attach(std::shared_ptr<Renderbuffer> p_renderbuffer, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index)
{
	OPENSANDBOX_ASSERT(p_renderbuffer != nullptr, "Cannot attach a null renderbuffer to a framebuffer");

	const uint32_t attachmentPoint = GetAttachmentPoint(p_attachment, p_index);

	glNamedFramebufferRenderbuffer(m_id, attachmentPoint, GL_RENDERBUFFER, p_renderbuffer->GetID());

	m_renderbuffers[attachmentPoint] = std::move(p_renderbuffer);
	m_isValidated = false;
}

void OpenSandbox::Buffers::Framebuffer::AttachLayer(std::shared_ptr<OpenSandbox::Resources::ATexture> p_texture, uint32_t p_layer, OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index)
{
	OPENSANDBOX_ASSERT(p_texture != nullptr, "Cannot attach a null texture to a framebuffer");

	const uint32_t attachmentPoint = GetAttachmentPoint(p_attachment, p_index);

	glNamedFramebufferTextureLayer(m_id, attachmentPoint, p_texture->GetID(), 0, static_cast<GLint>(p_layer));

	m_layers[attachmentPoint] = std::move(p_texture);
	m_isValidated = false;
}

bool OpenSandbox::Buffers::Framebuffer::Validate()
{
	m_isValidated = glCheckNamedFramebufferStatus(m_id, GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;

	return m_isValidated;
}

bool OpenSandbox::Buffers::Framebuffer::IsValid() const
{
	return m_isValidated;
}

void OpenSandbox::Buffers::Framebuffer::Resize(uint32_t p_width, uint32_t p_height)
{
	// Resized textures have a new ID, attach them again.
	for (const auto& [attachmentPoint, texture] : m_textures)
	{
		texture->Resize(p_width, p_height);

		glNamedFramebufferTexture(m_id, attachmentPoint, texture->GetID(), 0);
	}

	for (const auto& [attachmentPoint, renderbuffer] : m_renderbuffers)
	{
		renderbuffer->Resize(static_cast<uint16_t>(p_width), static_cast<uint16_t>(p_height));
	}

	Validate();
}

std::shared_ptr<OpenSandbox::Resources::Texture2D> OpenSandbox::Buffers::Framebuffer::GetTexture(OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index) const
{
	const auto it = m_textures.find(GetAttachmentPoint(p_attachment, p_index));

	return it != m_textures.end() ? it->second : nullptr;
}

std::shared_ptr<OpenSandbox::Buffers::Renderbuffer> OpenSandbox::Buffers::Framebuffer::GetRenderbuffer(OpenSandbox::Settings::EFramebufferAttachment p_attachment, uint32_t p_index) const
{
	const auto it = m_renderbuffers.find(GetAttachmentPoint(p_attachment, p_index));

	return it != m_renderbuffers.end() ? it->second : nullptr;
}

void OpenSandbox::Buffers::Framebuffer::SetTargetDrawBuffer(uint32_t p_index)
{
	glNamedFramebufferDrawBuffer(m_id, GL_COLOR_ATTACHMENT0 + p_index);
}

void OpenSandbox::Buffers::Framebuffer::SetTargetDrawBuffers(uint32_t p_count)
{
	std::vector<GLenum> drawBuffers(p_count);

	for (uint32_t i = 0; i < p_count; ++i)
	{
		drawBuffers[i] = GL_COLOR_ATTACHMENT0 + i;
	}

	glNamedFramebufferDrawBuffers(m_id, static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());
}

void OpenSandbox::Buffers::Framebuffer::DisableDrawBuffer()
{
	glNamedFramebufferDrawBuffer(m_id, GL_NONE);
}

void OpenSandbox::Buffers::Framebuffer::SetTargetReadBuffer(uint32_t p_index)
{
	glNamedFramebufferReadBuffer(m_id, GL_COLOR_ATTACHMENT0 + p_index);
}

void OpenSandbox::Buffers::Framebuffer::DisableReadBuffer()
{
	glNamedFramebufferReadBuffer(m_id, GL_NONE);
}

void OpenSandbox::Buffers::Framebuffer::BlitToBackBuffer(uint32_t p_backBufferWidth, uint32_t p_backBufferHeight, bool p_colorBuffer, bool p_depthBuffer) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot blit a framebuffer that has not been validated");

	const std::pair<uint32_t, uint32_t> size = GetSize(p_colorBuffer ? OpenSandbox::Settings::EFramebufferAttachment::COLOR : OpenSandbox::Settings::EFramebufferAttachment::DEPTH);

	GLbitfield mask = 0;

	if (p_colorBuffer)
	{
		mask |= GL_COLOR_BUFFER_BIT;
	}

	if (p_depthBuffer)
	{
		mask |= GL_DEPTH_BUFFER_BIT;
	}

	// Depth can only be blitted with GL_NEAREST.
	glBlitNamedFramebuffer(
		m_id, 0,
		0, 0, static_cast<GLint>(size.first), static_cast<GLint>(size.second),
		0, 0, static_cast<GLint>(p_backBufferWidth), static_cast<GLint>(p_backBufferHeight),
		mask, p_depthBuffer ? GL_NEAREST : GL_LINEAR
	);
}

void OpenSandbox::Buffers::Framebuffer::BlitFromBackBuffer(uint32_t p_backBufferWidth, uint32_t p_backBufferHeight, bool p_colorBuffer, bool p_depthBuffer) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot blit to a framebuffer that has not been validated");

	const std::pair<uint32_t, uint32_t> size = GetSize(p_colorBuffer ? OpenSandbox::Settings::EFramebufferAttachment::COLOR : OpenSandbox::Settings::EFramebufferAttachment::DEPTH);

	GLbitfield mask = 0;

	if (p_colorBuffer)
	{
		mask |= GL_COLOR_BUFFER_BIT;
	}

	if (p_depthBuffer)
	{
		mask |= GL_DEPTH_BUFFER_BIT;
	}

	// Depth can only be blitted with GL_NEAREST.
	glBlitNamedFramebuffer(
		0, m_id,
		0, 0, static_cast<GLint>(p_backBufferWidth), static_cast<GLint>(p_backBufferHeight),
		0, 0, static_cast<GLint>(size.first), static_cast<GLint>(size.second),
		mask, p_depthBuffer ? GL_NEAREST : GL_LINEAR
	);
}

void OpenSandbox::Buffers::Framebuffer::BlitTo(const Framebuffer& p_destination, bool p_colorBuffer, bool p_depthBuffer) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot blit a framebuffer that has not been validated");
	OPENSANDBOX_ASSERT(p_destination.IsValid(), "Cannot blit to a framebuffer that has not been validated");

	const OpenSandbox::Settings::EFramebufferAttachment attachment = p_colorBuffer ? OpenSandbox::Settings::EFramebufferAttachment::COLOR : OpenSandbox::Settings::EFramebufferAttachment::DEPTH;

	const std::pair<uint32_t, uint32_t> size = GetSize(attachment);
	const std::pair<uint32_t, uint32_t> destinationSize = p_destination.GetSize(attachment);

	GLbitfield mask = 0;

	if (p_colorBuffer)
	{
		mask |= GL_COLOR_BUFFER_BIT;
	}

	if (p_depthBuffer)
	{
		mask |= GL_DEPTH_BUFFER_BIT;
	}

	// Depth can only be blitted with GL_NEAREST.
	glBlitNamedFramebuffer(
		m_id, p_destination.GetID(),
		0, 0, static_cast<GLint>(size.first), static_cast<GLint>(size.second),
		0, 0, static_cast<GLint>(destinationSize.first), static_cast<GLint>(destinationSize.second),
		mask, p_depthBuffer ? GL_NEAREST : GL_LINEAR
	);
}

uint32_t OpenSandbox::Buffers::Framebuffer::GetID() const
{
	return m_id;
}

std::pair<uint32_t, uint32_t> OpenSandbox::Buffers::Framebuffer::GetSize(OpenSandbox::Settings::EFramebufferAttachment p_attachment) const
{
	const uint32_t attachmentPoint = GetAttachmentPoint(p_attachment, 0);

	if (const auto it = m_textures.find(attachmentPoint); it != m_textures.end())
	{
		return { it->second->GetWidth(), it->second->GetHeight() };
	}

	if (const auto it = m_renderbuffers.find(attachmentPoint); it != m_renderbuffers.end())
	{
		return { it->second->GetWidth(), it->second->GetHeight() };
	}

	return { 0, 0 };
}

const std::string& OpenSandbox::Buffers::Framebuffer::GetDebugName() const
{
	return m_debugName;
}
