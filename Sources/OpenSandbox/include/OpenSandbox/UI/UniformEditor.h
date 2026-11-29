#pragma once

#include <string>

#include "OpenSandbox/Resources/Shader.h"

namespace OpenSandbox::UI
{
	class UniformEditor final
	{
	public:
		void Draw(const std::string& p_name, Resources::Shader& p_shader);

	private:
		static constexpr float DRAG_SPEED = 0.01f;
		static constexpr float PANEL_WIDTH = 380.0f;
	};
}
