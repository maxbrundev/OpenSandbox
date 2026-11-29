#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <utility>

#include "OpenSandbox/Windowing/Settings/WindowSettings.h"

struct GLFWwindow;

namespace OpenSandbox::Windowing
{
	class Window
	{
	public:
		Window(const Settings::WindowSettings& p_windowSettings);
		~Window();

		Window(const Window& p_other) = delete;
		Window& operator=(const Window& p_other) = delete;

		void PollEvents() const;
		void SwapBuffers() const;

		void SetShouldClose(bool p_value);
		void SetTitle(const std::string& p_title);
		void SetVSync(bool p_enable);
		void SetRefreshCallback(std::function<void()> p_callback);

		bool ShouldClose() const;
		bool IsFullscreen() const;
		bool IsVSyncEnabled() const;

		const std::pair<uint32_t, uint32_t>& GetSize() const;

		float GetAspectRatio() const;

		double GetElapsedTime() const;

		GLFWwindow* GetGLFWWindow() const;

	private:
		void CreateGLFWWindow(const Settings::WindowSettings& p_windowSettings);

		void OnResizeWindow(uint32_t p_width, uint32_t p_height);
		void OnRefreshWindow();

	private:
		GLFWwindow* m_glfwWindow;

		std::function<void()> m_refreshCallback;

		std::string m_title;
		std::pair<uint32_t, uint32_t> m_size;

		bool m_isFullscreen;
		bool m_isVSyncEnabled;
	};
}
