#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Buffers/Renderbuffer.h"

OpenSandbox::Buffers::Renderbuffer::Renderbuffer()
{
	glCreateRenderbuffers(1, &m_id);
}

OpenSandbox::Buffers::Renderbuffer::~Renderbuffer()
{
	if (m_id != 0)
	{
		glDeleteRenderbuffers(1, &m_id);
	}
}

void OpenSandbox::Buffers::Renderbuffer::Bind() const
{
	glBindRenderbuffer(GL_RENDERBUFFER, m_id);
}

void OpenSandbox::Buffers::Renderbuffer::Unbind() const
{
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
}

uint32_t OpenSandbox::Buffers::Renderbuffer::GetID() const
{
	return m_id;
}

void OpenSandbox::Buffers::Renderbuffer::Allocate(uint16_t p_width, uint16_t p_height, OpenSandbox::Settings::EInternalFormat p_format, uint8_t p_samples)
{
	m_width = p_width;
	m_height = p_height;
	m_format = p_format;
	m_samples = p_samples;

	glNamedRenderbufferStorageMultisample(m_id, m_samples, static_cast<GLenum>(p_format), p_width, p_height);

	m_isAllocated = true;
}

bool OpenSandbox::Buffers::Renderbuffer::IsValid() const
{
	return m_isAllocated;
}

void OpenSandbox::Buffers::Renderbuffer::Resize(uint16_t p_width, uint16_t p_height)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot resize a renderbuffer that has not been allocated");
	m_width = p_width;
	m_height = p_height;

	glNamedRenderbufferStorageMultisample(m_id, m_samples, static_cast<GLenum>(m_format), p_width, p_height);
}

uint16_t OpenSandbox::Buffers::Renderbuffer::GetWidth() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot get width of an invalid renderbuffer");

	return m_width;
}

uint16_t OpenSandbox::Buffers::Renderbuffer::GetHeight() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot get height of an invalid renderbuffer");

	return m_height;
}

uint8_t OpenSandbox::Buffers::Renderbuffer::GetSamples() const
{
	return m_samples;
}
