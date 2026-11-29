#include <array>

#include <glad/glad.h>

#include <glm/gtc/type_ptr.hpp>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Resources/ShaderProgram.h"

namespace
{
	constexpr bool IsReservedUniform(std::string_view p_name)
	{
		return p_name.starts_with("ubo_") || p_name.starts_with("ReflectionUBO");
	}
}

int32_t OpenSandbox::Resources::ShaderProgram::GetUniformLocation(std::string_view p_name) const
{
	const std::string name(p_name);

	const auto it = m_uniformsLocationCache.find(name);

	if (it != m_uniformsLocationCache.end())
	{
		return static_cast<int32_t>(it->second);
	}

	const int32_t location = glGetUniformLocation(m_id, name.c_str());

	if (location >= 0)
	{
		m_uniformsLocationCache.emplace(name, static_cast<uint32_t>(location));
	}

	return location;
}

OpenSandbox::Resources::ShaderProgram::ShaderProgram() : m_id(glCreateProgram())
{
}

OpenSandbox::Resources::ShaderProgram::~ShaderProgram()
{
	if (m_id != 0)
	{
		glDeleteProgram(m_id);
	}
}

void OpenSandbox::Resources::ShaderProgram::Attach(const ShaderStage& p_stage)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot attach a stage to an invalid shader program");
	glAttachShader(m_id, p_stage.GetID());
	m_attachedStages.emplace_back(p_stage);
}

void OpenSandbox::Resources::ShaderProgram::Detach(const ShaderStage& p_stage)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot detach a stage from an invalid shader program");
	glDetachShader(m_id, p_stage.GetID());

	auto& stages = m_attachedStages;
	stages.erase(
		std::remove_if(stages.begin(), stages.end(),
			[&p_stage](const auto& p_ref)
			{
				return p_ref.get().GetID() == p_stage.GetID();
			}),
		stages.end()
	);
}

void OpenSandbox::Resources::ShaderProgram::DetachAll()
{
	for (auto& stage : m_attachedStages)
	{
		glDetachShader(m_id, stage.get().GetID());
	}

	m_attachedStages.clear();
}

OpenSandbox::Data::ShaderLinkingResult OpenSandbox::Resources::ShaderProgram::Link()
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot link an invalid shader program");
	glLinkProgram(m_id);

	GLint linkStatus = 0;
	glGetProgramiv(m_id, GL_LINK_STATUS, &linkStatus);
	const bool success = (linkStatus == GL_TRUE);

	std::string message;

	if (!success)
	{
		GLint logLength = 0;
		glGetProgramiv(m_id, GL_INFO_LOG_LENGTH, &logLength);

		if (logLength > 0)
		{
			message.resize(static_cast<size_t>(logLength));
			glGetProgramInfoLog(m_id, logLength, nullptr, message.data());
		}
	}

	return { .Success = success, .Log = std::move(message) };
}

void OpenSandbox::Resources::ShaderProgram::Bind() const
{
	glUseProgram(m_id);
}

void OpenSandbox::Resources::ShaderProgram::Unbind() const
{
	glUseProgram(0);
}

uint32_t OpenSandbox::Resources::ShaderProgram::GetID() const
{
	return m_id;
}

bool OpenSandbox::Resources::ShaderProgram::IsValid() const
{
	return m_id != 0;
}

const OpenSandbox::Data::UniformInfo* OpenSandbox::Resources::ShaderProgram::GetUniformInfo(std::string_view p_name) const
{
	const auto it = m_uniforms.find(std::string(p_name));

	if (it == m_uniforms.end())
	{
		return nullptr;
	}

	return &it->second;
}

const std::unordered_map<std::string, OpenSandbox::Data::UniformInfo>& OpenSandbox::Resources::ShaderProgram::GetUniforms() const
{
	return m_uniforms;
}

#define DECLARE_SET_UNIFORM_FUNCTION(type, func, ...) \
template<> \
void OpenSandbox::Resources::ShaderProgram::SetUniform<type>(std::string_view p_name, const type& p_value) \
{ \
	if (const int32_t location = GetUniformLocation(p_name); location >= 0) \
	{ \
		func(m_id, location, __VA_ARGS__); \
	} \
}

#define DECLARE_GET_UNIFORM_FUNCTION(type, gl_type, func) \
template<> \
type OpenSandbox::Resources::ShaderProgram::GetUniform<type>(std::string_view p_name) const \
{ \
	type result{}; \
	if (const int32_t location = GetUniformLocation(p_name); location >= 0) \
	{ \
		func(m_id, location, reinterpret_cast<gl_type*>(&result)); \
	} \
	return result; \
}

DECLARE_SET_UNIFORM_FUNCTION(int, glProgramUniform1i, p_value)
DECLARE_SET_UNIFORM_FUNCTION(unsigned int, glProgramUniform1ui, p_value)
DECLARE_SET_UNIFORM_FUNCTION(bool, glProgramUniform1i, static_cast<GLint>(p_value))
DECLARE_SET_UNIFORM_FUNCTION(float, glProgramUniform1f, p_value)
DECLARE_SET_UNIFORM_FUNCTION(glm::vec2, glProgramUniform2fv, 1, glm::value_ptr(p_value))
DECLARE_SET_UNIFORM_FUNCTION(glm::vec3, glProgramUniform3fv, 1, glm::value_ptr(p_value))
DECLARE_SET_UNIFORM_FUNCTION(glm::vec4, glProgramUniform4fv, 1, glm::value_ptr(p_value))
DECLARE_SET_UNIFORM_FUNCTION(glm::mat3, glProgramUniformMatrix3fv, 1, GL_FALSE, glm::value_ptr(p_value))
DECLARE_SET_UNIFORM_FUNCTION(glm::mat4, glProgramUniformMatrix4fv, 1, GL_FALSE, glm::value_ptr(p_value))

DECLARE_GET_UNIFORM_FUNCTION(int, GLint, glGetUniformiv)
DECLARE_GET_UNIFORM_FUNCTION(unsigned int, GLuint, glGetUniformuiv)
DECLARE_GET_UNIFORM_FUNCTION(float, GLfloat, glGetUniformfv)
DECLARE_GET_UNIFORM_FUNCTION(glm::vec2, GLfloat, glGetUniformfv)
DECLARE_GET_UNIFORM_FUNCTION(glm::vec3, GLfloat, glGetUniformfv)
DECLARE_GET_UNIFORM_FUNCTION(glm::vec4, GLfloat, glGetUniformfv)
DECLARE_GET_UNIFORM_FUNCTION(glm::mat3, GLfloat, glGetUniformfv)
DECLARE_GET_UNIFORM_FUNCTION(glm::mat4, GLfloat, glGetUniformfv)

template<>
bool OpenSandbox::Resources::ShaderProgram::GetUniform<bool>(std::string_view p_name) const
{
	return GetUniform<int>(p_name) != 0;
}

void OpenSandbox::Resources::ShaderProgram::QueryUniforms()
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot query uniforms on an invalid shader program");

	m_uniformsLocationCache.clear();
	m_uniforms.clear();

	GLint activeUniformCount = 0;
	glGetProgramiv(m_id, GL_ACTIVE_UNIFORMS, &activeUniformCount);

	std::array<GLchar, 256> nameBuffer;

	for (GLint i = 0; i < activeUniformCount; ++i)
	{
		GLint arraySize = 0;
		GLenum type = 0;
		GLsizei actualLength = 0;

		glGetActiveUniform(m_id, i, static_cast<GLsizei>(nameBuffer.size()), &actualLength, &arraySize, &type, nameBuffer.data());

		const std::string name(nameBuffer.data(), static_cast<size_t>(actualLength));

		if (IsReservedUniform(name))
		{
			continue;
		}

		const int32_t location = glGetUniformLocation(m_id, name.c_str());

		if (location < 0)
		{
			continue;
		}

		m_uniformsLocationCache.emplace(name, static_cast<uint32_t>(location));

		const OpenSandbox::Settings::EUniformType uniformType = static_cast<OpenSandbox::Settings::EUniformType>(type);

		std::any defaultValue;
		switch (type)
		{
		case GL_BOOL: defaultValue = GetUniform<bool>(name); break;
		case GL_INT: defaultValue = GetUniform<int>(name); break;
		case GL_UNSIGNED_INT: defaultValue = GetUniform<unsigned int>(name); break;
		case GL_FLOAT: defaultValue = GetUniform<float>(name); break;
		case GL_FLOAT_VEC2: defaultValue = GetUniform<glm::vec2>(name); break;
		case GL_FLOAT_VEC3: defaultValue = GetUniform<glm::vec3>(name); break;
		case GL_FLOAT_VEC4: defaultValue = GetUniform<glm::vec4>(name); break;
		case GL_FLOAT_MAT3: defaultValue = GetUniform<glm::mat3>(name); break;
		case GL_FLOAT_MAT4: defaultValue = GetUniform<glm::mat4>(name); break;
		case GL_SAMPLER_2D: defaultValue = std::make_any<void*>(nullptr); break;
		case GL_SAMPLER_CUBE: defaultValue = std::make_any<void*>(nullptr); break;
		default: continue;
		}

		m_uniforms.emplace(name, OpenSandbox::Data::UniformInfo {
			.Type = uniformType,
			.Name = name,
			.DefaultValue = defaultValue
		});
	}
}
