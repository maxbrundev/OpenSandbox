#pragma once

#include <cstdint>

namespace OpenSandbox::Queries
{
	class TimerQuery final
	{
	public:
		TimerQuery();
		~TimerQuery();

		TimerQuery(const TimerQuery& p_other) = delete;
		TimerQuery& operator=(const TimerQuery& p_other) = delete;

		void Begin();
		void End();

		bool IsResultAvailable() const;
		uint64_t GetElapsedNanoseconds();
		float GetElapsedMilliseconds();

		uint32_t GetID() const;

	private:
		uint32_t m_id = 0;
		uint64_t m_elapsedNanoseconds = 0;
		bool m_isRunning = false;
		bool m_hasPendingResult = false;
	};
}
