#include <algorithm>

#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/Texture3D.h"

OpenSandbox::Resources::Texture3D::Texture3D(uint32_t p_width, uint32_t p_height, uint32_t p_depth, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps, std::string_view p_debugName) :
ATexture(GL_TEXTURE_3D, p_format, true, p_debugName),
m_width(std::max(1u, p_width)),
m_height(std::max(1u, p_height)),
m_depth(std::max(1u, p_depth))
{
	m_mipLevels = p_useMipmaps ? ComputeMipLevels(m_width, m_height, m_depth) : 1;

	glTextureStorage3D(m_id, static_cast<GLsizei>(m_mipLevels), static_cast<GLenum>(GetInternalFormat()), static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), static_cast<GLsizei>(m_depth));
}

void OpenSandbox::Resources::Texture3D::Upload(const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type)
{
	OPENSANDBOX_ASSERT(p_data != nullptr, "Cannot upload a texture from a null pointer");

	glTextureSubImage3D(m_id, 0, 0, 0, 0, static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), static_cast<GLsizei>(m_depth), static_cast<GLenum>(p_format), static_cast<GLenum>(p_type), p_data);
}

uint32_t OpenSandbox::Resources::Texture3D::GetWidth() const
{
	return m_width;
}

uint32_t OpenSandbox::Resources::Texture3D::GetHeight() const
{
	return m_height;
}

uint32_t OpenSandbox::Resources::Texture3D::GetDepth() const
{
	return m_depth;
}
