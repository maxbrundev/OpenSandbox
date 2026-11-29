#include "OpenSandbox/Resources/Shader.h"

#include <fstream>
#include <sstream>
#include <system_error>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Debug/Logger.h"
#include "OpenSandbox/Resources/ShaderStage.h"

namespace
{
	bool ReadFile(const std::string& p_path, std::string& p_outSource)
	{
		std::ifstream file(p_path);

		if (!file.is_open())
		{
			return false;
		}

		std::stringstream stream;
		stream << file.rdbuf();

		p_outSource = stream.str();

		return true;
	}

	std::filesystem::file_time_type GetLastWriteTime(const std::string& p_path)
	{
		std::error_code error;

		const std::filesystem::file_time_type result = std::filesystem::last_write_time(p_path, error);

		return error ? std::filesystem::file_time_type{} : result;
	}
}

void OpenSandbox::Resources::Shader::AddStage(OpenSandbox::Settings::EShaderType p_type, const std::string& p_path)
{
	m_sources.push_back({ .Type = p_type, .Path = p_path });
}

bool OpenSandbox::Resources::Shader::Compile()
{
	m_log.clear();

	std::vector<std::unique_ptr<OpenSandbox::Resources::ShaderStage>> stages;

	for (ShaderSource& source : m_sources)
	{
		source.LastWriteTime = GetLastWriteTime(source.Path);

		std::string code;

		if (!ReadFile(source.Path, code))
		{
			m_log = "Cannot open shader file: " + source.Path;
			OPENSANDBOX_LOG_ERROR(m_log);

			return false;
		}

		std::unique_ptr<OpenSandbox::Resources::ShaderStage> stage = std::make_unique<OpenSandbox::Resources::ShaderStage>(source.Type);
		stage->Upload(code);

		const OpenSandbox::Data::ShaderCompilationResult result = stage->Compile();

		if (!result.Success)
		{
			m_log = source.Path + "\n" + result.Log;
			OPENSANDBOX_LOG_ERROR(m_log);

			return false;
		}

		stages.push_back(std::move(stage));
	}

	std::unique_ptr<OpenSandbox::Resources::ShaderProgram> program = std::make_unique<OpenSandbox::Resources::ShaderProgram>();

	for (const std::unique_ptr<OpenSandbox::Resources::ShaderStage>& stage : stages)
	{
		program->Attach(*stage);
	}

	const OpenSandbox::Data::ShaderLinkingResult result = program->Link();

	program->DetachAll();

	if (!result.Success)
	{
		m_log = result.Log;
		OPENSANDBOX_LOG_ERROR(m_log);

		return false;
	}

	program->QueryUniforms();

	if (m_program)
	{
		KeepUniformValues(*program);
	}

	m_program = std::move(program);

	return true;
}

// Linking resets the uniforms, the values edited from the UI are copied from the previous program.
void OpenSandbox::Resources::Shader::KeepUniformValues(OpenSandbox::Resources::ShaderProgram& p_program) const
{
	for (const auto& [name, info] : p_program.GetUniforms())
	{
		const OpenSandbox::Data::UniformInfo* previous = m_program->GetUniformInfo(name);

		if (!previous || previous->Type != info.Type || IsUniformDriven(name))
		{
			continue;
		}

		switch (info.Type)
		{
		case OpenSandbox::Settings::EUniformType::BOOL: p_program.SetUniform(name, m_program->GetUniform<bool>(name)); break;
		case OpenSandbox::Settings::EUniformType::INT: p_program.SetUniform(name, m_program->GetUniform<int>(name)); break;
		case OpenSandbox::Settings::EUniformType::UNSIGNED_INT: p_program.SetUniform(name, m_program->GetUniform<unsigned int>(name)); break;
		case OpenSandbox::Settings::EUniformType::FLOAT: p_program.SetUniform(name, m_program->GetUniform<float>(name)); break;
		case OpenSandbox::Settings::EUniformType::VEC2: p_program.SetUniform(name, m_program->GetUniform<glm::vec2>(name)); break;
		case OpenSandbox::Settings::EUniformType::VEC3: p_program.SetUniform(name, m_program->GetUniform<glm::vec3>(name)); break;
		case OpenSandbox::Settings::EUniformType::VEC4: p_program.SetUniform(name, m_program->GetUniform<glm::vec4>(name)); break;
		default: break;
		}
	}
}

bool OpenSandbox::Resources::Shader::IsUniformDriven(std::string_view p_name) const
{
	return m_drivenUniforms.find(p_name) != m_drivenUniforms.end();
}

bool OpenSandbox::Resources::Shader::HasChanged() const
{
	for (const ShaderSource& source : m_sources)
	{
		if (GetLastWriteTime(source.Path) != source.LastWriteTime)
		{
			return true;
		}
	}

	return false;
}

bool OpenSandbox::Resources::Shader::RecompileIfChanged()
{
	if (!HasChanged())
	{
		return false;
	}

	return Compile();
}

void OpenSandbox::Resources::Shader::Bind() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot bind a shader that has not been compiled");
	m_program->Bind();
}

void OpenSandbox::Resources::Shader::Unbind() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot unbind a shader that has not been compiled");
	m_program->Unbind();
}

bool OpenSandbox::Resources::Shader::IsValid() const
{
	return m_program != nullptr;
}

OpenSandbox::Resources::ShaderProgram& OpenSandbox::Resources::Shader::GetProgram() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot get the program of a shader that has not been compiled");

	return *m_program;
}

const std::string& OpenSandbox::Resources::Shader::GetLog() const
{
	return m_log;
}
