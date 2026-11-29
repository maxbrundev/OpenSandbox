#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Queries/TimerQuery.h"

OpenSandbox::Queries::TimerQuery::TimerQuery()
{
	glCreateQueries(GL_TIME_ELAPSED, 1, &m_id);
}

OpenSandbox::Queries::TimerQuery::~TimerQuery()
{
	if (m_id != 0)
	{
		glDeleteQueries(1, &m_id);
	}
}

void OpenSandbox::Queries::TimerQuery::Begin()
{
	OPENSANDBOX_ASSERT(!m_isRunning, "Cannot begin a timer query that is already running");

	if (m_hasPendingResult && !IsResultAvailable())
	{
		return;
	}

	GetElapsedNanoseconds();

	glBeginQuery(GL_TIME_ELAPSED, m_id);
	m_isRunning = true;
}

void OpenSandbox::Queries::TimerQuery::End()
{
	if (!m_isRunning)
	{
		return;
	}

	glEndQuery(GL_TIME_ELAPSED);
	m_isRunning = false;
	m_hasPendingResult = true;
}

bool OpenSandbox::Queries::TimerQuery::IsResultAvailable() const
{
	if (!m_hasPendingResult)
	{
		return false;
	}

	GLint available = 0;
	glGetQueryObjectiv(m_id, GL_QUERY_RESULT_AVAILABLE, &available);

	return available == GL_TRUE;
}

uint64_t OpenSandbox::Queries::TimerQuery::GetElapsedNanoseconds()
{
	if (IsResultAvailable())
	{
		GLuint64 result = 0;
		glGetQueryObjectui64v(m_id, GL_QUERY_RESULT, &result);

		m_elapsedNanoseconds = static_cast<uint64_t>(result);
		m_hasPendingResult = false;
	}

	return m_elapsedNanoseconds;
}

float OpenSandbox::Queries::TimerQuery::GetElapsedMilliseconds()
{
	return static_cast<float>(GetElapsedNanoseconds()) / 1000000.0f;
}

uint32_t OpenSandbox::Queries::TimerQuery::GetID() const
{
	return m_id;
}
