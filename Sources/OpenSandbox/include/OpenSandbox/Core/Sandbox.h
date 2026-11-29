#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "OpenSandbox/Core/AApplication.h"
#include "OpenSandbox/Core/AExperiment.h"
#include "OpenSandbox/Core/SandboxContext.h"
#include "OpenSandbox/UI/UniformEditor.h"

namespace OpenSandbox::Core
{
	class Sandbox final : public AApplication
	{
	public:
		Sandbox(const Windowing::Settings::WindowSettings& p_windowSettings);

		template<class T>
		void RegisterExperiment(const std::string& p_name, const std::string& p_description);

		bool SelectExperiment(const std::string& p_name);

	protected:
		void OnResize(uint32_t p_width, uint32_t p_height) override;
		void OnFixedUpdate(float p_fixedDeltaTime) override;
		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		struct ExperimentEntry
		{
			std::string Name;
			std::string Description;
			std::function<std::unique_ptr<AExperiment>(const SandboxContext&)> Create;
		};

		void LoadPendingExperiment();

	private:
		static constexpr float PANEL_WIDTH = 380.0f;
		static constexpr float PANEL_MARGIN = 20.0f;

		SandboxContext m_context;

		std::vector<ExperimentEntry> m_entries;
		std::unique_ptr<AExperiment> m_experiment;

		UI::UniformEditor m_uniformEditor;

		int32_t m_currentIndex = -1;
		int32_t m_pendingIndex = -1;
	};
}

#include "OpenSandbox/Core/Sandbox.inl"
