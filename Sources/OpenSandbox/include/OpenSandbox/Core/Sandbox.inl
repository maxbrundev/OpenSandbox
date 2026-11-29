#pragma once

#include "OpenSandbox/Core/Sandbox.h"

namespace OpenSandbox::Core
{
	template<class T>
	void Sandbox::RegisterExperiment(const std::string& p_name, const std::string& p_description)
	{
		ExperimentEntry entry;
		entry.Name = p_name;
		entry.Description = p_description;
		entry.Create = [](const SandboxContext& p_context)
		{
			return std::make_unique<T>(p_context);
		};

		m_entries.push_back(std::move(entry));

		if (m_pendingIndex < 0)
		{
			m_pendingIndex = 0;
		}
	}
}
