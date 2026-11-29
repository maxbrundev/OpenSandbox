#include "OpenSandbox/Profiling/CPU/CPUProfiler.h"

#include <algorithm>

#include "OpenSandbox/Debug/Assertion.h"

OpenSandbox::Profiling::CPUProfiler::CPUProfiler()
{
	m_lastTime = std::chrono::steady_clock::now();
}

OpenSandbox::Profiling::CPUProfilerReport OpenSandbox::Profiling::CPUProfiler::GenerateReport() const
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	CPUProfilerReport report;

	if (m_elapsedFrames == 0)
	{
		return report;
	}

	const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - m_lastTime;

	report.ElapsedFrames = m_elapsedFrames;
	report.ElapsedTime = elapsed.count();

	for (std::thread::id workingThreadID : m_workingThreads)
	{
		const auto iterator = m_threadNames.find(workingThreadID);

		if (iterator != m_threadNames.end())
		{
			report.WorkingThreadNames.emplace_back(iterator->second);
		}
		else
		{
			report.WorkingThreadNames.emplace_back("Unnamed Thread");
		}
	}

	for (const ScopeData& scopeData : m_scopesData)
	{
		if (scopeData.ParentIndex == -1)
		{
			AddScopeDataToReport(report, scopeData, elapsed.count(), 0);
		}
	}

	return report;
}

void OpenSandbox::Profiling::CPUProfiler::AddScopeDataToReport(CPUProfilerReport& p_report, const ScopeData& p_scopeData, double p_elapsedTime, uint32_t p_depth) const
{
	if (p_scopeData.Calls == 0)
	{
		return;
	}

	p_report.ScopeReports.push_back({ p_scopeData.Name, p_scopeData.Duration, (p_scopeData.Duration / p_elapsedTime) * 100.0, p_scopeData.Calls, p_depth });

	for (uint32_t childIndex : p_scopeData.ChildrenIndices)
	{
		AddScopeDataToReport(p_report, m_scopesData[childIndex], p_elapsedTime, p_depth + 1);
	}
}

void OpenSandbox::Profiling::CPUProfiler::ClearHistory()
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	for (ScopeData& scopeData : m_scopesData)
	{
		scopeData.Duration = 0.0;
		scopeData.Calls = 0;
	}

	m_workingThreads.clear();
	m_elapsedFrames = 0;

	m_lastTime = std::chrono::steady_clock::now();
}

void OpenSandbox::Profiling::CPUProfiler::Update()
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	if (m_isEnabled)
	{
		++m_elapsedFrames;
	}
}

void OpenSandbox::Profiling::CPUProfiler::BeginScope(std::string_view p_name)
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	std::vector<ActiveScope>& activeScopes = m_activeScopes[std::this_thread::get_id()];

	activeScopes.push_back({ FindOrCreateScopeData(p_name), std::chrono::steady_clock::now() });
}

void OpenSandbox::Profiling::CPUProfiler::EndScope()
{
	const std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

	const std::lock_guard<std::mutex> lock(m_mutex);

	const std::thread::id thread = std::this_thread::get_id();

	std::vector<ActiveScope>& activeScopes = m_activeScopes[thread];

	OPENSANDBOX_ASSERT(!activeScopes.empty(), "Cannot end a CPU profiler scope that has not been begun on this thread");

	const ActiveScope scope = activeScopes.back();

	activeScopes.pop_back();

	if (m_isEnabled)
	{
		const std::chrono::duration<double> elapsed = end - scope.Start;

		m_scopesData[scope.ScopeIndex].Duration += elapsed.count();
		++m_scopesData[scope.ScopeIndex].Calls;

		if (std::find(m_workingThreads.begin(), m_workingThreads.end(), thread) == m_workingThreads.end())
		{
			m_workingThreads.push_back(thread);
		}
	}

	if (activeScopes.empty())
	{
		m_activeScopes.erase(thread);
	}
}

void OpenSandbox::Profiling::CPUProfiler::SetThreadName(const std::thread::id p_id, const std::string& p_name)
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	m_threadNames[p_id] = p_name;
}

uint32_t OpenSandbox::Profiling::CPUProfiler::FindOrCreateScopeData(std::string_view p_name)
{
	for (uint32_t i = 0; i < m_scopesData.size(); ++i)
	{
		if (m_scopesData[i].Name == p_name)
		{
			return i;
		}
	}

	const uint32_t index = static_cast<uint32_t>(m_scopesData.size());

	const std::thread::id threadID = std::this_thread::get_id();

	std::vector<ActiveScope>& activeScopes = m_activeScopes[threadID];

	int32_t parentIndex = -1;

	if (!activeScopes.empty())
	{
		const ActiveScope& latestActiveScope = activeScopes.back();

		parentIndex = static_cast<int32_t>(latestActiveScope.ScopeIndex);

		m_scopesData[parentIndex].ChildrenIndices.push_back(index);
	}

	ScopeData scopeData;
	scopeData.Name = p_name;
	scopeData.ParentIndex = parentIndex;

	m_scopesData.push_back(std::move(scopeData));

	return index;
}

bool OpenSandbox::Profiling::CPUProfiler::IsEnabled() const
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	return m_isEnabled;
}

void OpenSandbox::Profiling::CPUProfiler::ToggleEnable()
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	m_isEnabled = !m_isEnabled;
}

void OpenSandbox::Profiling::CPUProfiler::Enable()
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	m_isEnabled = true;
}

void OpenSandbox::Profiling::CPUProfiler::Disable()
{
	const std::lock_guard<std::mutex> lock(m_mutex);

	m_isEnabled = false;
}
