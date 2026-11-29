#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Buffers/Buffer.h"

OpenSandbox::Buffers::Buffer::Buffer(OpenSandbox::Settings::EBufferType p_type) : m_type(p_type)
{
	glCreateBuffers(1, &m_id);
}

OpenSandbox::Buffers::Buffer::~Buffer()
{
	if (m_id != 0)
	{
		glDeleteBuffers(1, &m_id);
	}
}

bool OpenSandbox::Buffers::Buffer::IsValid() const
{
	return m_id != 0;
}

uint64_t OpenSandbox::Buffers::Buffer::GetSize() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot get size of an invalid buffer");

	return m_allocatedBytes;
}

bool OpenSandbox::Buffers::Buffer::IsEmpty() const
{
	return GetSize() == 0;
}

bool OpenSandbox::Buffers::Buffer::IsPersistent() const
{
	return m_mappedData != nullptr;
}

void* OpenSandbox::Buffers::Buffer::GetMappedData() const
{
	OPENSANDBOX_ASSERT(IsPersistent(), "Cannot get the mapped data of a buffer that is not persistent");

	return m_mappedData;
}

uint64_t OpenSandbox::Buffers::Buffer::Allocate(uint64_t p_sizeInBytes, OpenSandbox::Settings::EBufferUsage p_usage)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot allocate memory for an invalid buffer");
	OPENSANDBOX_ASSERT(!IsPersistent(), "Cannot reallocate a persistent buffer, its storage is immutable");
	glNamedBufferData(m_id, static_cast<GLsizeiptr>(p_sizeInBytes), nullptr, static_cast<GLenum>(p_usage));
	m_allocatedBytes = p_sizeInBytes;

	return p_sizeInBytes;
}

uint64_t OpenSandbox::Buffers::Buffer::AllocatePersistent(uint64_t p_sizeInBytes, bool p_readable)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot allocate memory for an invalid buffer");
	OPENSANDBOX_ASSERT(m_allocatedBytes == 0, "Cannot allocate persistent storage for a buffer that is already allocated");

	GLbitfield flags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;

	if (p_readable)
	{
		flags |= GL_MAP_READ_BIT;
	}

	glNamedBufferStorage(m_id, static_cast<GLsizeiptr>(p_sizeInBytes), nullptr, flags);
	m_mappedData = glMapNamedBufferRange(m_id, 0, static_cast<GLsizeiptr>(p_sizeInBytes), flags);
	m_allocatedBytes = p_sizeInBytes;

	return p_sizeInBytes;
}

void OpenSandbox::Buffers::Buffer::Upload(const void* p_data)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot upload data to an invalid buffer");
	OPENSANDBOX_ASSERT(!IsEmpty(), "Cannot upload data to an empty buffer");
	glNamedBufferSubData(m_id, 0, static_cast<GLsizeiptr>(m_allocatedBytes), p_data);
}

void OpenSandbox::Buffers::Buffer::Upload(const void* p_data, OpenSandbox::Data::BufferMemoryRange p_range)
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot upload data to an invalid buffer");
	OPENSANDBOX_ASSERT(!IsEmpty(), "Cannot upload data to an empty buffer");
	glNamedBufferSubData(
		m_id,
		static_cast<GLintptr>(p_range.Offset),
		static_cast<GLsizeiptr>(p_range.Size),
		p_data
	);
}

void OpenSandbox::Buffers::Buffer::Clear()
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot clear an invalid buffer");
	OPENSANDBOX_ASSERT(!IsEmpty(), "Cannot clear an empty buffer");
	glClearNamedBufferData(m_id, GL_R8UI, GL_RED_INTEGER, GL_UNSIGNED_BYTE, nullptr);
}

void OpenSandbox::Buffers::Buffer::Read(void* p_data, OpenSandbox::Data::BufferMemoryRange p_range) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot read data from an invalid buffer");
	OPENSANDBOX_ASSERT(!IsEmpty(), "Cannot read data from an empty buffer");
	glGetNamedBufferSubData(m_id, static_cast<GLintptr>(p_range.Offset), static_cast<GLsizeiptr>(p_range.Size), p_data);
}

void OpenSandbox::Buffers::Buffer::Bind() const
{
	OPENSANDBOX_ASSERT(m_type != OpenSandbox::Settings::EBufferType::UNKNOWN, "Cannot bind a buffer without a type, give the type to bind it as");
	Bind(m_type);
}

void OpenSandbox::Buffers::Buffer::Bind(OpenSandbox::Settings::EBufferType p_type) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot bind an invalid buffer");
	glBindBuffer(static_cast<GLenum>(p_type), m_id);
}

void OpenSandbox::Buffers::Buffer::BindIndexed(uint32_t p_index) const
{
	OPENSANDBOX_ASSERT(m_type != OpenSandbox::Settings::EBufferType::UNKNOWN, "Cannot bind a buffer without a type, give the type to bind it as");
	BindIndexed(m_type, p_index);
}

void OpenSandbox::Buffers::Buffer::BindIndexed(OpenSandbox::Settings::EBufferType p_type, uint32_t p_index) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot bind an invalid buffer");
	glBindBufferBase(static_cast<GLenum>(p_type), p_index, m_id);
}

void OpenSandbox::Buffers::Buffer::BindRange(uint32_t p_index, OpenSandbox::Data::BufferMemoryRange p_range) const
{
	OPENSANDBOX_ASSERT(m_type != OpenSandbox::Settings::EBufferType::UNKNOWN, "Cannot bind a buffer without a type, give the type to bind it as");
	BindRange(m_type, p_index, p_range);
}

void OpenSandbox::Buffers::Buffer::BindRange(OpenSandbox::Settings::EBufferType p_type, uint32_t p_index, OpenSandbox::Data::BufferMemoryRange p_range) const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot bind an invalid buffer");
	glBindBufferRange(static_cast<GLenum>(p_type), p_index, m_id, static_cast<GLintptr>(p_range.Offset), static_cast<GLsizeiptr>(p_range.Size));
}

void OpenSandbox::Buffers::Buffer::Unbind() const
{
	OPENSANDBOX_ASSERT(m_type != OpenSandbox::Settings::EBufferType::UNKNOWN, "Cannot unbind a buffer without a type, give the type it was bound as");
	Unbind(m_type);
}

void OpenSandbox::Buffers::Buffer::Unbind(OpenSandbox::Settings::EBufferType p_type) const
{
	glBindBuffer(static_cast<GLenum>(p_type), 0);
}

uint32_t OpenSandbox::Buffers::Buffer::GetID() const
{
	OPENSANDBOX_ASSERT(IsValid(), "Cannot get ID of an invalid buffer");

	return m_id;
}

OpenSandbox::Settings::EBufferType OpenSandbox::Buffers::Buffer::GetType() const
{
	return m_type;
}
