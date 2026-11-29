#include <algorithm>

#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/Texture2D.h"

OpenSandbox::Resources::Texture2D::Texture2D(uint32_t p_width, uint32_t p_height, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps, std::string_view p_debugName) :
ATexture(GL_TEXTURE_2D, p_format, false, p_debugName),
m_width(std::max(1u, p_width)),
m_height(std::max(1u, p_height)),
m_useMipmaps(p_useMipmaps)
{
	Allocate();
}

void OpenSandbox::Resources::Texture2D::Allocate()
{
	m_mipLevels = m_useMipmaps ? ComputeMipLevels(m_width, m_height) : 1;

	glTextureStorage2D(m_id, static_cast<GLsizei>(m_mipLevels), static_cast<GLenum>(GetInternalFormat()), static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height));
}

void OpenSandbox::Resources::Texture2D::Upload(const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type)
{
	OPENSANDBOX_ASSERT(p_data != nullptr, "Cannot upload a texture from a null pointer");

	glTextureSubImage2D(m_id, 0, 0, 0, static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), static_cast<GLenum>(p_format), static_cast<GLenum>(p_type), p_data);
}

void OpenSandbox::Resources::Texture2D::Resize(uint32_t p_width, uint32_t p_height)
{
	// Immutable storage: resizing means a new texture with a new ID.
	Destroy();

	m_width = std::max(1u, p_width);
	m_height = std::max(1u, p_height);

	Create();
	Allocate();
}

uint32_t OpenSandbox::Resources::Texture2D::GetWidth() const
{
	return m_width;
}

uint32_t OpenSandbox::Resources::Texture2D::GetHeight() const
{
	return m_height;
}
