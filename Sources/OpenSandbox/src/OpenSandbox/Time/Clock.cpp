#include "OpenSandbox/Time/Clock.h"

#include <cfloat>

void OpenSandbox::Time::Clock::Initialize()
{
	m_deltaTime = 0.0f;
	m_unclampedDeltaTime = 0.0f;
	m_averageDeltaTime = 0.0f;

	m_currentTime = std::chrono::steady_clock::now();
	m_lastTime = m_currentTime;

	m_isInitialized = true;
}

void OpenSandbox::Time::Clock::Update()
{
	m_currentTime = std::chrono::steady_clock::now();
	m_elapsedTime = m_currentTime - m_lastTime;
	m_lastTime = m_currentTime;

	if (m_isInitialized)
	{
		m_unclampedDeltaTime = static_cast<float>(m_elapsedTime.count());
		m_deltaTime = m_elapsedTime.count() > MAX_DELTA_TIME ? static_cast<float>(MAX_DELTA_TIME) : m_unclampedDeltaTime;
		m_timeSinceStart += m_deltaTime * m_timeScale;

		if (m_averageDeltaTime <= 0.0f)
		{
			m_averageDeltaTime = m_deltaTime;
		}
		else
		{
			m_averageDeltaTime += (m_deltaTime - m_averageDeltaTime) * AVERAGE_SMOOTHING;
		}
	}
	else
	{
		Initialize();
	}
}

void OpenSandbox::Time::Clock::SetTimeScale(float p_timeScale)
{
	m_timeScale = p_timeScale;
}

float OpenSandbox::Time::Clock::GetTimeScale() const
{
	return m_timeScale;
}

float OpenSandbox::Time::Clock::GetFrameRate() const
{
	return m_unclampedDeltaTime > 0.0f ? 1.0f / m_unclampedDeltaTime : FLT_MAX;
}

float OpenSandbox::Time::Clock::GetAverageFrameRate() const
{
	return m_averageDeltaTime > 0.0f ? 1.0f / m_averageDeltaTime : FLT_MAX;
}

float OpenSandbox::Time::Clock::GetDeltaTime() const
{
	return m_deltaTime * m_timeScale;
}

float OpenSandbox::Time::Clock::GetUnclampedDeltaTime() const
{
	return m_unclampedDeltaTime;
}

float OpenSandbox::Time::Clock::GetTimeSinceStart() const
{
	return m_timeSinceStart;
}
