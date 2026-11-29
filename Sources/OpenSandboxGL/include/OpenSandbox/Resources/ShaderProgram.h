#pragma once

#include <concepts>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>

#include "OpenSandbox/Resources/ShaderStage.h"
#include "OpenSandbox/Data/ShaderLinkingResult.h"
#include "OpenSandbox/Data/UniformInfo.h"

namespace OpenSandbox::Resources
{
	template<typename T>
	concept UniformType =
		std::same_as<T, float> ||
		std::same_as<T, int> ||
		std::same_as<T, unsigned int> ||
		std::same_as<T, bool> ||
		std::same_as<T, glm::vec2> ||
		std::same_as<T, glm::vec3> ||
		std::same_as<T, glm::vec4> ||
		std::same_as<T, glm::mat3> ||
		std::same_as<T, glm::mat4>;

	class ShaderProgram final
	{
	public:
		ShaderProgram();
		~ShaderProgram();

		ShaderProgram(const ShaderProgram& p_other) = delete;
		ShaderProgram& operator=(const ShaderProgram& p_other) = delete;

		void Attach(const ShaderStage& p_stage);
		void Detach(const ShaderStage& p_stage);
		void DetachAll();

		OpenSandbox::Data::ShaderLinkingResult Link();

		void Bind() const;
		void Unbind() const;

		void QueryUniforms();

		template<UniformType T>
		void SetUniform(std::string_view p_name, const T& p_value);

		template<UniformType T>
		T GetUniform(std::string_view p_name) const;

		const OpenSandbox::Data::UniformInfo* GetUniformInfo(std::string_view p_name) const;
		const std::unordered_map<std::string, OpenSandbox::Data::UniformInfo>& GetUniforms() const;

		uint32_t GetID() const;
		bool IsValid() const;

	private:
		int32_t GetUniformLocation(std::string_view p_name) const;

	private:
		const uint32_t m_id = 0;
		mutable std::unordered_map<std::string, uint32_t> m_uniformsLocationCache;
		std::unordered_map<std::string, OpenSandbox::Data::UniformInfo> m_uniforms;
		std::vector<std::reference_wrapper<const ShaderStage>> m_attachedStages;
	};
}
