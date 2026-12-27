#include "OpenSandbox/Profiling/GPU/GPUProfiler.h"

#include <algorithm>

#include "OpenSandbox/Debug/Assertion.h"

OpenSandbox::Profiling::GPUProfiler::GPUProfiler(Context::Driver& p_driver) : m_driver(p_driver)
{
}

void OpenSandbox::Profiling::GPUProfiler::BeginFrame()
{
	OPENSANDBOX_ASSERT(!m_isFrameActive, "Cannot begin a GPU profiler frame that is already active");

	if (m_isClearRequested)
	{
		for (ScopeData& scopeData : m_scopesData)
		{
			scopeData.IsMeasured = false;
			scopeData.UsedTimestampTicketsCount = 0;
		}

		m_isFramePending = false;
		m_isClearRequested = false;
	}

	if (!m_isEnabled)
	{
		return;
	}

	ProcessPendingScopes();
	GenerateSamples();

	m_isFrameActive = true;

	BeginScope("Frame");
}

void OpenSandbox::Profiling::GPUProfiler::EndFrame()
{
	if (!m_isFrameActive)
	{
		return;
	}

	EndScope();

	OPENSANDBOX_ASSERT(m_activeScopeIndices.empty(), "Every GPU profiler scope must be ended before the end of the frame");

	m_isFrameActive = false;
	m_isFramePending = true;
}

void OpenSandbox::Profiling::GPUProfiler::BeginScope(std::string_view p_name)
{
	m_driver.PushDebugGroup(p_name);

	if (!m_isFrameActive)
	{
		return;
	}

	const uint32_t scopeIndex = FindOrCreateScopeData(p_name);

	OPENSANDBOX_ASSERT(std::find(m_activeScopeIndices.begin(), m_activeScopeIndices.end(), scopeIndex) == m_activeScopeIndices.end(), "Cannot begin a GPU profiler scope that is already begun");

	ScopeData& scopeData = m_scopesData[scopeIndex];

	if (!m_isFramePending)
	{
		if (scopeData.UsedTimestampTicketsCount == scopeData.TimestampTickets.size())
		{
			scopeData.TimestampTickets.push_back({ std::make_unique<Queries::TimestampQuery>(), std::make_unique<Queries::TimestampQuery>() });
		}

		scopeData.TimestampTickets[scopeData.UsedTimestampTicketsCount].Begin->Record();
	}

	m_activeScopeIndices.push_back(scopeIndex);
}

void OpenSandbox::Profiling::GPUProfiler::EndScope()
{
	m_driver.PopDebugGroup();

	if (!m_isFrameActive)
	{
		return;
	}

	OPENSANDBOX_ASSERT(!m_activeScopeIndices.empty(), "Cannot end a GPU profiler scope that has not been begun");

	ScopeData& scopeData = m_scopesData[m_activeScopeIndices.back()];

	if (!m_isFramePending)
	{
		scopeData.TimestampTickets[scopeData.UsedTimestampTicketsCount].End->Record();
		++scopeData.UsedTimestampTicketsCount;
	}

	m_activeScopeIndices.pop_back();
}

void OpenSandbox::Profiling::GPUProfiler::ClearScopesMeasures()
{
	m_isClearRequested = true;
}

void OpenSandbox::Profiling::GPUProfiler::Enable()
{
	m_isEnabled = true;
}

void OpenSandbox::Profiling::GPUProfiler::Disable()
{
	m_isEnabled = false;
}

bool OpenSandbox::Profiling::GPUProfiler::IsEnabled() const
{
	return m_isEnabled;
}

const std::vector<OpenSandbox::Profiling::GPUProfilerSample>& OpenSandbox::Profiling::GPUProfiler::GetSamples() const
{
	return m_samples;
}

float OpenSandbox::Profiling::GPUProfiler::GetFrameMilliseconds() const
{
	return m_samples.empty() ? 0.0f : m_samples.front().Milliseconds;
}

float OpenSandbox::Profiling::GPUProfiler::GetAverageFrameMilliseconds() const
{
	return m_samples.empty() ? 0.0f : m_samples.front().AverageMilliseconds;
}

uint32_t OpenSandbox::Profiling::GPUProfiler::FindOrCreateScopeData(std::string_view p_name)
{
	for (uint32_t i = 0; i < m_scopesData.size(); ++i)
	{
		if (m_scopesData[i].Name == p_name)
		{
			return i;
		}
	}

	const uint32_t index = static_cast<uint32_t>(m_scopesData.size());

	int32_t parentIndex = -1;

	if (!m_activeScopeIndices.empty())
	{
		parentIndex = static_cast<int32_t>(m_activeScopeIndices.back());

		m_scopesData[parentIndex].ChildrenIndices.push_back(index);
	}

	ScopeData scopeData;
	scopeData.Name = p_name;
	scopeData.ParentIndex = parentIndex;

	m_scopesData.push_back(std::move(scopeData));

	return index;
}

void OpenSandbox::Profiling::GPUProfiler::ProcessPendingScopes()
{
	if (!m_isFramePending)
	{
		return;
	}

	const ScopeData& frameScopeData = m_scopesData[0];

	// The GPU answers a query later. Reading it before it is available would block the CPU.
	// The frame ends last, so every scope is available with it.
	if (!frameScopeData.TimestampTickets[frameScopeData.UsedTimestampTicketsCount - 1].End->IsResultAvailable())
	{
		return;
	}

	for (ScopeData& scopeData : m_scopesData)
	{
		++scopeData.IdleFrames;

		if (scopeData.UsedTimestampTicketsCount > 0)
		{
			uint64_t totalNanoseconds = 0;

			for (uint32_t i = 0; i < scopeData.UsedTimestampTicketsCount; ++i)
			{
				const uint64_t beginNanoseconds = scopeData.TimestampTickets[i].Begin->GetNanoseconds();
				const uint64_t endNanoseconds = scopeData.TimestampTickets[i].End->GetNanoseconds();

				totalNanoseconds += endNanoseconds - beginNanoseconds;
			}

			scopeData.Milliseconds = static_cast<float>(totalNanoseconds) / 1000000.0f;

			if (scopeData.IsMeasured)
			{
				scopeData.AverageMilliseconds += (scopeData.Milliseconds - scopeData.AverageMilliseconds) * AVERAGE_SMOOTHING;
				scopeData.AverageCalls += (static_cast<float>(scopeData.UsedTimestampTicketsCount) - scopeData.AverageCalls) * AVERAGE_SMOOTHING;
			}
			else
			{
				scopeData.AverageMilliseconds = scopeData.Milliseconds;
				scopeData.AverageCalls = static_cast<float>(scopeData.UsedTimestampTicketsCount);
			}

			scopeData.IdleFrames = 0;
			scopeData.IsMeasured = true;
			scopeData.UsedTimestampTicketsCount = 0;
		}
		else if (scopeData.IsMeasured)
		{
			scopeData.AverageMilliseconds += (0.0f - scopeData.AverageMilliseconds) * AVERAGE_SMOOTHING;
			scopeData.AverageCalls += (0.0f - scopeData.AverageCalls) * AVERAGE_SMOOTHING;
		}
	}

	m_isFramePending = false;
}

void OpenSandbox::Profiling::GPUProfiler::GenerateSamples()
{
	m_samples.clear();

	if (!m_scopesData.empty())
	{
		AddScopeDataToSamples(m_scopesData[0], m_scopesData[0].AverageMilliseconds, 0);
	}
}

void OpenSandbox::Profiling::GPUProfiler::AddScopeDataToSamples(const ScopeData& p_scopeData, float p_frameAverageMilliseconds, uint32_t p_depth)
{
	if (!p_scopeData.IsMeasured || p_scopeData.IdleFrames > MAX_IDLE_FRAMES)
	{
		return;
	}

	GPUProfilerSample sample;
	sample.Name = p_scopeData.Name;
	sample.Percentage = p_frameAverageMilliseconds > 0.0f ? p_scopeData.AverageMilliseconds / p_frameAverageMilliseconds * 100.0f : 100.0f;
	sample.Depth = p_depth;
	sample.Milliseconds = p_scopeData.Milliseconds;
	sample.AverageMilliseconds = p_scopeData.AverageMilliseconds;
	sample.AverageCalls = p_scopeData.AverageCalls;

	m_samples.push_back(std::move(sample));

	for (uint32_t childIndex : p_scopeData.ChildrenIndices)
	{
		AddScopeDataToSamples(m_scopesData[childIndex], p_frameAverageMilliseconds, p_depth + 1);
	}
}
