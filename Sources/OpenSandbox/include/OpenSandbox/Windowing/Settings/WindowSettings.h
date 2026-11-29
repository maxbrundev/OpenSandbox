#pragma once

#include <cstdint>
#include <string>

namespace OpenSandbox::Windowing::Settings
{
	struct WindowSettings
	{
		std::string Title = "OpenSandbox";
		uint32_t Width = 1280;
		uint32_t Height = 720;
		uint8_t Samples = 4;
		bool Resizable = true;
		bool Fullscreen = false;
		bool VSync = true;
		bool DebugContext = true;
	};
}
