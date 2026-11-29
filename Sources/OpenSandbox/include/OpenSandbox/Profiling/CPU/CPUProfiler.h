#pragma once

#include <chrono>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

#include "OpenSandbox/Profiling/CPU/CPUProfilerReport.h"

namespace OpenSandbox::Profiling
{
	class CPUProfiler final
	{
	public:
		CPUProfiler();

		CPUProfilerReport GenerateReport() const;

		void ClearHistory();

		void Update();

		void BeginScope(std::string_view p_name);
		void EndScope();

		void SetThreadName(const std::thread::id p_id, const std::string& p_name);

		bool IsEnabled() const;
		void ToggleEnable();
		void Enable();
		void Disable();

	private:
		struct ScopeData
		{
			std::string Name;
			double Duration = 0.0;
			uint64_t Calls = 0;
			int32_t ParentIndex = -1;
			std::vector<uint32_t> ChildrenIndices;
		};

		struct ActiveScope
		{
			uint32_t ScopeIndex = 0;
			std::chrono::steady_clock::time_point Start;
		};

		uint32_t FindOrCreateScopeData(std::string_view p_name);
		void AddScopeDataToReport(CPUProfilerReport& p_report, const ScopeData& p_scopeData, double p_elapsedTime, uint32_t p_depth) const;

	private:
		std::chrono::steady_clock::time_point m_lastTime;

		bool m_isEnabled = true;

		mutable std::mutex m_mutex;

		std::vector<ScopeData> m_scopesData;
		std::unordered_map<std::thread::id, std::vector<ActiveScope>> m_activeScopes;
		std::vector<std::thread::id> m_workingThreads;
		std::unordered_map<std::thread::id, std::string> m_threadNames;

		uint32_t m_elapsedFrames = 0;
	};
}
