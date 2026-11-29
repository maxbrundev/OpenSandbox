#pragma once

#include <cstdint>

namespace OpenSandbox::Queries
{
	class TimestampQuery final
	{
	public:
		TimestampQuery();
		~TimestampQuery();

		TimestampQuery(const TimestampQuery& p_other) = delete;
		TimestampQuery& operator=(const TimestampQuery& p_other) = delete;

		void Record() const;

		bool IsResultAvailable() const;
		uint64_t GetNanoseconds() const;

		uint32_t GetID() const;

	private:
		uint32_t m_id = 0;
	};
}
