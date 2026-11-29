#include "OpenSandbox/Windowing/Window.h"

#include <stdexcept>
#include <utility>

#include <GLFW/glfw3.h>

OpenSandbox::Windowing::Window::Window(const Settings::WindowSettings& p_windowSettings) :
m_glfwWindow(nullptr),
m_title(p_windowSettings.Title),
m_size{p_windowSettings.Width, p_windowSettings.Height},
m_isFullscreen(p_windowSettings.Fullscreen),
m_isVSyncEnabled(p_windowSettings.VSync)
{
	CreateGLFWWindow(p_windowSettings);
	SetVSync(m_isVSyncEnabled);
}

OpenSandbox::Windowing::Window::~Window()
{
	glfwDestroyWindow(m_glfwWindow);
	glfwTerminate();
}

void OpenSandbox::Windowing::Window::CreateGLFWWindow(const Settings::WindowSettings& p_windowSettings)
{
	if (!glfwInit())
	{
		throw std::runtime_error("Failed to initialize GLFW");
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, p_windowSettings.DebugContext ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_RESIZABLE, p_windowSettings.Resizable ? GLFW_TRUE : GLFW_FALSE);
	glfwWindowHint(GLFW_SAMPLES, static_cast<int>(p_windowSettings.Samples));

	GLFWmonitor* monitor = m_isFullscreen ? glfwGetPrimaryMonitor() : nullptr;

	m_glfwWindow = glfwCreateWindow(static_cast<int>(m_size.first), static_cast<int>(m_size.second), m_title.c_str(), monitor, nullptr);

	if (!m_glfwWindow)
	{
		glfwTerminate();
		throw std::runtime_error("Failed to create GLFW Window, OpenGL 4.6 is required");
	}

	glfwMakeContextCurrent(m_glfwWindow);
	glfwSetWindowUserPointer(m_glfwWindow, this);

	glfwSetFramebufferSizeCallback(m_glfwWindow, [](GLFWwindow* p_window, int p_width, int p_height)
	{
		Window* window = static_cast<Window*>(glfwGetWindowUserPointer(p_window));

		window->OnResizeWindow(static_cast<uint32_t>(p_width), static_cast<uint32_t>(p_height));
	});

	glfwSetWindowRefreshCallback(m_glfwWindow, [](GLFWwindow* p_window)
	{
		Window* window = static_cast<Window*>(glfwGetWindowUserPointer(p_window));

		window->OnRefreshWindow();
	});

	int width;
	int height;

	glfwGetFramebufferSize(m_glfwWindow, &width, &height);

	OnResizeWindow(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
}

void OpenSandbox::Windowing::Window::OnResizeWindow(uint32_t p_width, uint32_t p_height)
{
	if (p_width == 0 || p_height == 0)
	{
		return;
	}

	m_size.first = p_width;
	m_size.second = p_height;
}

void OpenSandbox::Windowing::Window::OnRefreshWindow()
{
	if (m_refreshCallback)
	{
		m_refreshCallback();
	}
}

void OpenSandbox::Windowing::Window::PollEvents() const
{
	glfwPollEvents();
}

void OpenSandbox::Windowing::Window::SwapBuffers() const
{
	glfwSwapBuffers(m_glfwWindow);
}

void OpenSandbox::Windowing::Window::SetShouldClose(bool p_value)
{
	glfwSetWindowShouldClose(m_glfwWindow, p_value ? GLFW_TRUE : GLFW_FALSE);
}

void OpenSandbox::Windowing::Window::SetTitle(const std::string& p_title)
{
	m_title = p_title;
	glfwSetWindowTitle(m_glfwWindow, m_title.c_str());
}

void OpenSandbox::Windowing::Window::SetVSync(bool p_enable)
{
	m_isVSyncEnabled = p_enable;
	glfwSwapInterval(m_isVSyncEnabled ? 1 : 0);
}

void OpenSandbox::Windowing::Window::SetRefreshCallback(std::function<void()> p_callback)
{
	m_refreshCallback = std::move(p_callback);
}

bool OpenSandbox::Windowing::Window::ShouldClose() const
{
	return glfwWindowShouldClose(m_glfwWindow) == GLFW_TRUE;
}

bool OpenSandbox::Windowing::Window::IsFullscreen() const
{
	return m_isFullscreen;
}

bool OpenSandbox::Windowing::Window::IsVSyncEnabled() const
{
	return m_isVSyncEnabled;
}

const std::pair<uint32_t, uint32_t>& OpenSandbox::Windowing::Window::GetSize() const
{
	return m_size;
}

float OpenSandbox::Windowing::Window::GetAspectRatio() const
{
	return static_cast<float>(m_size.first) / static_cast<float>(m_size.second);
}

double OpenSandbox::Windowing::Window::GetElapsedTime() const
{
	return glfwGetTime();
}

GLFWwindow* OpenSandbox::Windowing::Window::GetGLFWWindow() const
{
	return m_glfwWindow;
}
