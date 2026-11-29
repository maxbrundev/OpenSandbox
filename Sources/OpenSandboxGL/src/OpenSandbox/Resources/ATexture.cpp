#include <algorithm>

#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/ATexture.h"

OpenSandbox::Resources::ATexture::ATexture(uint32_t p_target, OpenSandbox::Settings::EInternalFormat p_format, bool p_isLayered, std::string_view p_debugName) :
m_target(p_target),
m_format(p_format),
m_isLayered(p_isLayered),
m_debugName(p_debugName)
{
	Create();
}

OpenSandbox::Resources::ATexture::~ATexture()
{
	Destroy();
}

void OpenSandbox::Resources::ATexture::Create()
{
	glCreateTextures(m_target, 1, &m_id);

	if (!m_debugName.empty())
	{
		glObjectLabel(GL_TEXTURE, m_id, static_cast<GLsizei>(m_debugName.size()), m_debugName.data());
	}

	// The default min filter needs mipmaps, without them the texture is black.
	glTextureParameteri(m_id, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTextureParameteri(m_id, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void OpenSandbox::Resources::ATexture::Destroy()
{
	if (m_id != 0)
	{
		glDeleteTextures(1, &m_id);
		m_id = 0;
	}
}

void OpenSandbox::Resources::ATexture::Bind(uint32_t p_slot) const
{
	glBindTextureUnit(static_cast<GLuint>(p_slot), m_id);
}

void OpenSandbox::Resources::ATexture::Unbind(uint32_t p_slot) const
{
	glBindTextureUnit(static_cast<GLuint>(p_slot), 0);
}

void OpenSandbox::Resources::ATexture::BindAsImage(uint32_t p_unit, OpenSandbox::Settings::EImageAccess p_access, uint32_t p_level) const
{
	OPENSANDBOX_ASSERT(p_level < m_mipLevels, "Cannot bind a mip level that the texture does not have");

	glBindImageTexture(static_cast<GLuint>(p_unit), m_id, static_cast<GLint>(p_level), m_isLayered ? GL_TRUE : GL_FALSE, 0, static_cast<GLenum>(p_access), static_cast<GLenum>(m_format));
}

void OpenSandbox::Resources::ATexture::GenerateMipmaps() const
{
	OPENSANDBOX_ASSERT(m_mipLevels > 1, "Cannot generate mipmaps for a texture created without them");

	glGenerateTextureMipmap(m_id);
}

uint32_t OpenSandbox::Resources::ATexture::GetID() const
{
	return m_id;
}

uint32_t OpenSandbox::Resources::ATexture::GetMipLevels() const
{
	return m_mipLevels;
}

OpenSandbox::Settings::EInternalFormat OpenSandbox::Resources::ATexture::GetInternalFormat() const
{
	return m_format;
}

const std::string& OpenSandbox::Resources::ATexture::GetDebugName() const
{
	return m_debugName;
}

uint32_t OpenSandbox::Resources::ATexture::ComputeMipLevels(uint32_t p_width, uint32_t p_height, uint32_t p_depth)
{
	uint32_t largestSide = std::max({ p_width, p_height, p_depth });
	uint32_t levels = 1;

	while (largestSide > 1)
	{
		largestSide /= 2;
		++levels;
	}

	return levels;
}
