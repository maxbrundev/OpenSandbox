#pragma once

#include <cstdint>
#include <string>

#include "OpenSandbox/Settings/EShaderType.h"
#include "OpenSandbox/Data/ShaderCompilationResult.h"

namespace OpenSandbox::Resources
{
	class ShaderStage final
	{
	public:
		ShaderStage(OpenSandbox::Settings::EShaderType p_type);
		~ShaderStage();

		ShaderStage(const ShaderStage& p_other) = delete;
		ShaderStage& operator=(const ShaderStage& p_other) = delete;

		void Upload(const std::string& p_source) const;
		OpenSandbox::Data::ShaderCompilationResult Compile() const;

		uint32_t GetID() const;

	private:
		uint32_t m_id = 0;
		OpenSandbox::Settings::EShaderType m_type = OpenSandbox::Settings::EShaderType::VERTEX;
	};
}
