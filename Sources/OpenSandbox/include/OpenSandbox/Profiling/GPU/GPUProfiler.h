#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "OpenSandbox/Context/Driver.h"
#include "OpenSandbox/Profiling/GPU/GPUProfilerSample.h"
#include "OpenSandbox/Queries/TimestampQuery.h"

namespace OpenSandbox::Profiling
{
	class GPUProfiler final
	{
	public:
		GPUProfiler(Context::Driver& p_driver);
		~GPUProfiler() = default;

		GPUProfiler(const GPUProfiler& p_other) = delete;
		GPUProfiler& operator=(const GPUProfiler& p_other) = delete;

		void BeginFrame();
		void EndFrame();

		void BeginScope(std::string_view p_name);
		void EndScope();

		void ClearScopesMeasures();

		void Enable();
		void Disable();
		bool IsEnabled() const;

		const std::vector<GPUProfilerSample>& GetSamples() const;
		float GetFrameMilliseconds() const;
		float GetAverageFrameMilliseconds() const;

	private:
		struct ScopeTimestampTicket
		{
			std::unique_ptr<Queries::TimestampQuery> Begin;
			std::unique_ptr<Queries::TimestampQuery> End;
		};

		struct ScopeData
		{
			std::string Name;
			float Milliseconds = 0.0f;
			float AverageMilliseconds = 0.0f;
			float AverageCalls = 0.0f;
			int32_t ParentIndex = -1;
			std::vector<uint32_t> ChildrenIndices;
			std::vector<ScopeTimestampTicket> TimestampTickets;
			uint32_t UsedTimestampTicketsCount = 0;
			uint32_t IdleFrames = 0;
			bool IsMeasured = false;
		};

		uint32_t FindOrCreateScopeData(std::string_view p_name);
		void ProcessPendingScopes();
		void GenerateSamples();
		void AddScopeDataToSamples(const ScopeData& p_scopeData, float p_frameAverageMilliseconds, uint32_t p_depth);

	private:
		static constexpr float AVERAGE_SMOOTHING = 0.05f;
		static constexpr uint32_t MAX_IDLE_FRAMES = 120;

		Context::Driver& m_driver;

		std::vector<ScopeData> m_scopesData;
		std::vector<uint32_t> m_activeScopeIndices;
		std::vector<GPUProfilerSample> m_samples;

		bool m_isEnabled = true;
		bool m_isFrameActive = false;
		bool m_isFramePending = false;
		bool m_isClearRequested = false;
	};
}
