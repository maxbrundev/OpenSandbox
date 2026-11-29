#include <glad/glad.h>

#include "OpenSandbox/Resources/Sampler.h"

OpenSandbox::Resources::Sampler::Sampler(const OpenSandbox::Data::SamplerDescriptor& p_descriptor) : m_descriptor(p_descriptor)
{
	glCreateSamplers(1, &m_id);

	glSamplerParameteri(m_id, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(m_descriptor.MinFilter));
	glSamplerParameteri(m_id, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(m_descriptor.MagFilter));
	glSamplerParameteri(m_id, GL_TEXTURE_WRAP_S, static_cast<GLint>(m_descriptor.WrapS));
	glSamplerParameteri(m_id, GL_TEXTURE_WRAP_T, static_cast<GLint>(m_descriptor.WrapT));
	glSamplerParameteri(m_id, GL_TEXTURE_WRAP_R, static_cast<GLint>(m_descriptor.WrapR));
	glSamplerParameterfv(m_id, GL_TEXTURE_BORDER_COLOR, &m_descriptor.BorderColor.x);

	if (m_descriptor.MaxAnisotropy > 1.0f)
	{
		glSamplerParameterf(m_id, GL_TEXTURE_MAX_ANISOTROPY, m_descriptor.MaxAnisotropy);
	}
}

OpenSandbox::Resources::Sampler::~Sampler()
{
	if (m_id != 0)
	{
		glDeleteSamplers(1, &m_id);
	}
}

void OpenSandbox::Resources::Sampler::Bind(uint32_t p_slot) const
{
	glBindSampler(static_cast<GLuint>(p_slot), m_id);
}

void OpenSandbox::Resources::Sampler::Unbind(uint32_t p_slot) const
{
	glBindSampler(static_cast<GLuint>(p_slot), 0);
}

uint32_t OpenSandbox::Resources::Sampler::GetID() const
{
	return m_id;
}

const OpenSandbox::Data::SamplerDescriptor& OpenSandbox::Resources::Sampler::GetDescriptor() const
{
	return m_descriptor;
}
