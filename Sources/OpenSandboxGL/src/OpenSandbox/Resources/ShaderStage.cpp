#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/ShaderStage.h"

OpenSandbox::Resources::ShaderStage::ShaderStage(OpenSandbox::Settings::EShaderType p_type) : m_type(p_type)
{
	m_id = glCreateShader(static_cast<GLenum>(p_type));
}

OpenSandbox::Resources::ShaderStage::~ShaderStage()
{
	if (m_id != 0)
	{
		glDeleteShader(m_id);
	}
}

void OpenSandbox::Resources::ShaderStage::Upload(const std::string& p_source) const
{
	OPENSANDBOX_ASSERT(m_id != 0, "Cannot upload source to an invalid shader stage");
	const char* sourcePtr = p_source.c_str();
	glShaderSource(m_id, 1, &sourcePtr, nullptr);
}

OpenSandbox::Data::ShaderCompilationResult OpenSandbox::Resources::ShaderStage::Compile() const
{
	OPENSANDBOX_ASSERT(m_id != 0, "Cannot compile an invalid shader stage");
	glCompileShader(m_id);

	GLint success = 0;
	glGetShaderiv(m_id, GL_COMPILE_STATUS, &success);

	OpenSandbox::Data::ShaderCompilationResult result;
	result.Success = (success == GL_TRUE);

	if (!result.Success)
	{
		GLint logLength = 0;
		glGetShaderiv(m_id, GL_INFO_LOG_LENGTH, &logLength);

		if (logLength > 0)
		{
			result.Log.resize(static_cast<size_t>(logLength));
			glGetShaderInfoLog(m_id, logLength, nullptr, result.Log.data());
		}
	}

	return result;
}

uint32_t OpenSandbox::Resources::ShaderStage::GetID() const
{
	return m_id;
}
