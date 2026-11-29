#include "OpenSandbox/UI/UniformEditor.h"

#include <algorithm>
#include <string_view>
#include <vector>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <imgui.h>

namespace
{
	bool IsEditable(OpenSandbox::Settings::EUniformType p_type)
	{
		switch (p_type)
		{
		case OpenSandbox::Settings::EUniformType::BOOL:
		case OpenSandbox::Settings::EUniformType::INT:
		case OpenSandbox::Settings::EUniformType::UNSIGNED_INT:
		case OpenSandbox::Settings::EUniformType::FLOAT:
		case OpenSandbox::Settings::EUniformType::VEC2:
		case OpenSandbox::Settings::EUniformType::VEC3:
		case OpenSandbox::Settings::EUniformType::VEC4:
			return true;

		default:
			return false;
		}
	}

	std::string FormatName(const std::string& p_name)
	{
		if (p_name.starts_with("u_") || p_name.starts_with("U_"))
		{
			return p_name.substr(2);
		}

		return p_name;
	}

	bool IsColor(const std::string& p_name)
	{
		const std::string_view name = p_name;

		return name.find("Color") != std::string_view::npos || name.find("Tint") != std::string_view::npos || name.find("Albedo") != std::string_view::npos;
	}
}

void OpenSandbox::UI::UniformEditor::Draw(const std::string& p_name, Resources::Shader& p_shader)
{
	ImGui::PushID(&p_shader);

	if (!p_shader.GetLog().empty())
	{
		ImGui::Separator();
		ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s shader", p_name.c_str());
		ImGui::PushTextWrapPos(PANEL_WIDTH);
		ImGui::TextUnformatted(p_shader.GetLog().c_str());
		ImGui::PopTextWrapPos();
	}

	if (!p_shader.IsValid())
	{
		ImGui::PopID();

		return;
	}

	Resources::ShaderProgram& program = p_shader.GetProgram();

	std::vector<std::string> names;

	for (const auto& [name, info] : program.GetUniforms())
	{
		if (IsEditable(info.Type) && !p_shader.IsUniformDriven(name) && name.find('[') == std::string::npos)
		{
			names.push_back(name);
		}
	}

	if (names.empty())
	{
		ImGui::PopID();

		return;
	}

	std::sort(names.begin(), names.end());

	ImGui::SeparatorText((p_name + " shader").c_str());

	for (const std::string& name : names)
	{
		const std::string label = FormatName(name);

		switch (program.GetUniformInfo(name)->Type)
		{
		case Settings::EUniformType::BOOL:
		{
			bool value = program.GetUniform<bool>(name);

			if (ImGui::Checkbox(label.c_str(), &value))
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::INT:
		{
			int value = program.GetUniform<int>(name);

			if (ImGui::DragInt(label.c_str(), &value))
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::UNSIGNED_INT:
		{
			unsigned int value = program.GetUniform<unsigned int>(name);

			if (ImGui::DragScalar(label.c_str(), ImGuiDataType_U32, &value))
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::FLOAT:
		{
			float value = program.GetUniform<float>(name);

			if (ImGui::DragFloat(label.c_str(), &value, DRAG_SPEED))
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::VEC2:
		{
			glm::vec2 value = program.GetUniform<glm::vec2>(name);

			if (ImGui::DragFloat2(label.c_str(), &value.x, DRAG_SPEED))
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::VEC3:
		{
			glm::vec3 value = program.GetUniform<glm::vec3>(name);

			const bool hasChanged = IsColor(name) ? ImGui::ColorEdit3(label.c_str(), &value.x) : ImGui::DragFloat3(label.c_str(), &value.x, DRAG_SPEED);

			if (hasChanged)
			{
				program.SetUniform(name, value);
			}

			break;
		}

		case Settings::EUniformType::VEC4:
		{
			glm::vec4 value = program.GetUniform<glm::vec4>(name);

			const bool hasChanged = IsColor(name) ? ImGui::ColorEdit4(label.c_str(), &value.x) : ImGui::DragFloat4(label.c_str(), &value.x, DRAG_SPEED);

			if (hasChanged)
			{
				program.SetUniform(name, value);
			}

			break;
		}

		default:
			break;
		}
	}

	ImGui::PopID();
}
