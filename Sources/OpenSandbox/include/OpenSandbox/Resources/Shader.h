#pragma once

#include <filesystem>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "OpenSandbox/Resources/ShaderProgram.h"
#include "OpenSandbox/Settings/EShaderType.h"

namespace OpenSandbox::Resources
{
	struct ShaderSource
	{
		OpenSandbox::Settings::EShaderType Type = OpenSandbox::Settings::EShaderType::VERTEX;
		std::string Path;
		std::filesystem::file_time_type LastWriteTime{};
	};

	class Shader
	{
	public:
		Shader() = default;
		~Shader() = default;

		Shader(const Shader& p_other) = delete;
		Shader& operator=(const Shader& p_other) = delete;

		void AddStage(OpenSandbox::Settings::EShaderType p_type, const std::string& p_path);

		bool Compile();
		bool HasChanged() const;
		bool RecompileIfChanged();

		template<OpenSandbox::Resources::UniformType T>
		void SetUniform(std::string_view p_name, const T& p_value);

		bool IsUniformDriven(std::string_view p_name) const;

		void Bind() const;
		void Unbind() const;

		bool IsValid() const;

		OpenSandbox::Resources::ShaderProgram& GetProgram() const;
		const std::string& GetLog() const;

	private:
		void KeepUniformValues(OpenSandbox::Resources::ShaderProgram& p_program) const;

	private:
		std::vector<ShaderSource> m_sources;
		std::unique_ptr<OpenSandbox::Resources::ShaderProgram> m_program;
		std::string m_log;
		std::set<std::string, std::less<>> m_drivenUniforms;
	};
}

#include "OpenSandbox/Resources/Shader.inl"
