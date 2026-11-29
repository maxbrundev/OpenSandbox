#pragma once

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/Shader.h"

namespace OpenSandbox::Resources
{
	template<UniformType T>
	void Shader::SetUniform(std::string_view p_name, const T& p_value)
	{
		OPENSANDBOX_ASSERT(IsValid(), "Cannot set a uniform on a shader that has not been compiled");

		if (m_drivenUniforms.find(p_name) == m_drivenUniforms.end())
		{
			m_drivenUniforms.emplace(p_name);
		}

		m_program->SetUniform(p_name, p_value);
	}
}
