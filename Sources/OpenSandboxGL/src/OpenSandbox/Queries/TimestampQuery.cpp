#include <glad/glad.h>

#include "OpenSandbox/Queries/TimestampQuery.h"

OpenSandbox::Queries::TimestampQuery::TimestampQuery()
{
	glCreateQueries(GL_TIMESTAMP, 1, &m_id);
}

OpenSandbox::Queries::TimestampQuery::~TimestampQuery()
{
	if (m_id != 0)
	{
		glDeleteQueries(1, &m_id);
	}
}

void OpenSandbox::Queries::TimestampQuery::Record() const
{
	glQueryCounter(m_id, GL_TIMESTAMP);
}

bool OpenSandbox::Queries::TimestampQuery::IsResultAvailable() const
{
	GLint available = 0;
	glGetQueryObjectiv(m_id, GL_QUERY_RESULT_AVAILABLE, &available);

	return available == GL_TRUE;
}

uint64_t OpenSandbox::Queries::TimestampQuery::GetNanoseconds() const
{
	GLuint64 result = 0;
	glGetQueryObjectui64v(m_id, GL_QUERY_RESULT, &result);

	return static_cast<uint64_t>(result);
}

uint32_t OpenSandbox::Queries::TimestampQuery::GetID() const
{
	return m_id;
}
