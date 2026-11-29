#include <algorithm>

#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/Texture2DArray.h"

OpenSandbox::Resources::Texture2DArray::Texture2DArray(uint32_t p_width, uint32_t p_height, uint32_t p_layers, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps, std::string_view p_debugName) :
ATexture(GL_TEXTURE_2D_ARRAY, p_format, true, p_debugName),
m_width(std::max(1u, p_width)),
m_height(std::max(1u, p_height)),
m_layers(std::max(1u, p_layers))
{
	m_mipLevels = p_useMipmaps ? ComputeMipLevels(m_width, m_height) : 1;

	glTextureStorage3D(m_id, static_cast<GLsizei>(m_mipLevels), static_cast<GLenum>(GetInternalFormat()), static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), static_cast<GLsizei>(m_layers));
}

void OpenSandbox::Resources::Texture2DArray::UploadLayer(uint32_t p_layer, const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type)
{
	OPENSANDBOX_ASSERT(p_layer < m_layers, "Cannot upload to a layer that the texture array does not have");
	OPENSANDBOX_ASSERT(p_data != nullptr, "Cannot upload a texture layer from a null pointer");

	glTextureSubImage3D(m_id, 0, 0, 0, static_cast<GLint>(p_layer), static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), 1, static_cast<GLenum>(p_format), static_cast<GLenum>(p_type), p_data);
}

uint32_t OpenSandbox::Resources::Texture2DArray::GetWidth() const
{
	return m_width;
}

uint32_t OpenSandbox::Resources::Texture2DArray::GetHeight() const
{
	return m_height;
}

uint32_t OpenSandbox::Resources::Texture2DArray::GetLayers() const
{
	return m_layers;
}
