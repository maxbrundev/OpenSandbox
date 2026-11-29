#include "OpenSandbox/Core/Sandbox.h"

#include <imgui.h>

OpenSandbox::Core::Sandbox::Sandbox(const Windowing::Settings::WindowSettings& p_windowSettings) :
AApplication(p_windowSettings),
m_context{ m_window, m_driver, m_gpuProfiler, m_cpuProfiler, m_clock }
{
}

bool OpenSandbox::Core::Sandbox::SelectExperiment(const std::string& p_name)
{
	for (size_t i = 0; i < m_entries.size(); ++i)
	{
		if (m_entries[i].Name == p_name)
		{
			m_pendingIndex = static_cast<int32_t>(i);

			return true;
		}
	}

	return false;
}

void OpenSandbox::Core::Sandbox::LoadPendingExperiment()
{
	if (m_pendingIndex == m_currentIndex || m_pendingIndex < 0)
	{
		return;
	}

	m_experiment.reset();

	const ExperimentEntry& entry = m_entries[static_cast<size_t>(m_pendingIndex)];

	m_experiment = entry.Create(m_context);
	m_currentIndex = m_pendingIndex;

	m_window.SetTitle("OpenSandbox - " + entry.Name);

	m_gpuProfiler.ClearScopesMeasures();
}

void OpenSandbox::Core::Sandbox::OnResize(uint32_t p_width, uint32_t p_height)
{
	if (m_experiment)
	{
		m_experiment->OnResize(p_width, p_height);
	}
}

void OpenSandbox::Core::Sandbox::OnFixedUpdate(float p_fixedDeltaTime)
{
	if (m_experiment)
	{
		m_experiment->OnFixedUpdate(p_fixedDeltaTime);
	}
}

void OpenSandbox::Core::Sandbox::OnUpdate(float p_deltaTime)
{
	LoadPendingExperiment();

	if (m_experiment)
	{
		m_experiment->RecompileShaders();
		m_experiment->OnUpdate(p_deltaTime);
	}
}

void OpenSandbox::Core::Sandbox::OnRender()
{
	if (m_experiment)
	{
		m_experiment->OnRender();
	}
	else
	{
		m_driver.Clear(true, true, true);
	}
}

void OpenSandbox::Core::Sandbox::OnRenderUI()
{
	ImGui::SetNextWindowPos(ImVec2(PANEL_MARGIN, PANEL_MARGIN), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(PANEL_WIDTH, 0.0f), ImGuiCond_FirstUseEver);

	ImGui::Begin("Sandbox", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

	if (m_currentIndex >= 0)
	{
		const ExperimentEntry& current = m_entries[static_cast<size_t>(m_currentIndex)];

		if (ImGui::BeginCombo("Experiment", current.Name.c_str()))
		{
			for (size_t i = 0; i < m_entries.size(); ++i)
			{
				const bool isSelected = static_cast<int32_t>(i) == m_currentIndex;

				if (ImGui::Selectable(m_entries[i].Name.c_str(), isSelected))
				{
					m_pendingIndex = static_cast<int32_t>(i);
				}
			}

			ImGui::EndCombo();
		}

		ImGui::PushTextWrapPos(PANEL_WIDTH);
		ImGui::TextDisabled("%s", current.Description.c_str());
		ImGui::PopTextWrapPos();
	}

	if (m_experiment)
	{
		ImGui::Separator();

		m_experiment->OnRenderUI();

		for (const AExperiment::RegisteredShader& shader : m_experiment->GetShaders())
		{
			m_uniformEditor.Draw(shader.first, shader.second.get());
		}
	}

	ImGui::End();
}
