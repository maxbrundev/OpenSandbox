#include <algorithm>

#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/TextureCube.h"

OpenSandbox::Resources::TextureCube::TextureCube(uint32_t p_size, OpenSandbox::Settings::EInternalFormat p_format, bool p_useMipmaps, std::string_view p_debugName) :
ATexture(GL_TEXTURE_CUBE_MAP, p_format, true, p_debugName),
m_size(std::max(1u, p_size))
{
	m_mipLevels = p_useMipmaps ? ComputeMipLevels(m_size, m_size) : 1;

	glTextureStorage2D(m_id, static_cast<GLsizei>(m_mipLevels), static_cast<GLenum>(GetInternalFormat()), static_cast<GLsizei>(m_size), static_cast<GLsizei>(m_size));
}

void OpenSandbox::Resources::TextureCube::UploadFace(OpenSandbox::Settings::ECubeFace p_face, const void* p_data, OpenSandbox::Settings::EPixelFormat p_format, OpenSandbox::Settings::EPixelType p_type)
{
	OPENSANDBOX_ASSERT(p_data != nullptr, "Cannot upload a cube face from a null pointer");

	// DSA: a cube map is an array of 6 layers, one per face.
	glTextureSubImage3D(m_id, 0, 0, 0, static_cast<GLint>(p_face), static_cast<GLsizei>(m_size), static_cast<GLsizei>(m_size), 1, static_cast<GLenum>(p_format), static_cast<GLenum>(p_type), p_data);
}

uint32_t OpenSandbox::Resources::TextureCube::GetSize() const
{
	return m_size;
}
