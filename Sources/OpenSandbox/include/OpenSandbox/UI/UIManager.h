#pragma once

#include "OpenSandbox/Windowing/Window.h"

namespace OpenSandbox::UI
{
	class UIManager
	{
	public:
		UIManager(const Windowing::Window& p_window);
		~UIManager();

		UIManager(const UIManager& p_other) = delete;
		UIManager& operator=(const UIManager& p_other) = delete;

		void BeginFrame();
		void EndFrame();
	};
}
