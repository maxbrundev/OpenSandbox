#include <glad/glad.h>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Buffers/VertexArray.h"

namespace
{
	uint32_t GetDataTypeSizeInBytes(OpenSandbox::Settings::EDataType p_type)
	{
		switch (p_type)
		{
		case OpenSandbox::Settings::EDataType::BYTE: return sizeof(GLbyte);
		case OpenSandbox::Settings::EDataType::UNSIGNED_BYTE: return sizeof(GLubyte);
		case OpenSandbox::Settings::EDataType::SHORT: return sizeof(GLshort);
		case OpenSandbox::Settings::EDataType::UNSIGNED_SHORT: return sizeof(GLushort);
		case OpenSandbox::Settings::EDataType::INT: return sizeof(GLint);
		case OpenSandbox::Settings::EDataType::UNSIGNED_INT: return sizeof(GLuint);
		case OpenSandbox::Settings::EDataType::FLOAT: return sizeof(GLfloat);
		case OpenSandbox::Settings::EDataType::DOUBLE: return sizeof(GLdouble);
		default: return 0;
		}
	}

	uint32_t CalculateTotalVertexSize(OpenSandbox::Data::VertexAttributeLayout p_attributes)
	{
		uint32_t result = 0;

		for (const auto& attribute : p_attributes)
		{
			result += GetDataTypeSizeInBytes(attribute.Type) * attribute.Count;
		}

		return result;
	}
}

OpenSandbox::Buffers::VertexArray::VertexArray()
{
	glCreateVertexArrays(1, &m_id);
}

OpenSandbox::Buffers::VertexArray::~VertexArray()
{
	if (m_id != 0)
	{
		glDeleteVertexArrays(1, &m_id);
	}
}

bool OpenSandbox::Buffers::VertexArray::IsValid() const
{
	return m_attributeCount > 0;
}

void OpenSandbox::Buffers::VertexArray::SetLayout(OpenSandbox::Data::VertexAttributeLayout p_attributes, VertexBuffer& p_vertexBuffer, IndexBuffer& p_indexBuffer)
{
	SetLayout(p_attributes, p_vertexBuffer);

	glVertexArrayElementBuffer(m_id, p_indexBuffer.GetID());
}

void OpenSandbox::Buffers::VertexArray::SetLayout(OpenSandbox::Data::VertexAttributeLayout p_attributes, VertexBuffer& p_vertexBuffer)
{
	OPENSANDBOX_ASSERT(m_id != 0, "Cannot set layout on an invalid vertex array");

	const GLsizei stride = static_cast<GLsizei>(CalculateTotalVertexSize(p_attributes));
	constexpr GLuint bindingIndex = 0;

	glVertexArrayVertexBuffer(m_id, bindingIndex, p_vertexBuffer.GetID(), 0, stride);

	uint32_t relativeOffset = 0;
	GLuint attributeIndex = 0;

	for (const auto& attribute : p_attributes)
	{
		glEnableVertexArrayAttrib(m_id, attributeIndex);

		const bool isIntegerType = attribute.Type != OpenSandbox::Settings::EDataType::FLOAT && attribute.Type != OpenSandbox::Settings::EDataType::DOUBLE;

		if (isIntegerType && !attribute.IsNormalized)
		{
			glVertexArrayAttribIFormat(
				m_id,
				attributeIndex,
				attribute.Count,
				static_cast<GLenum>(attribute.Type),
				relativeOffset
			);
		}
		else
		{
			glVertexArrayAttribFormat(
				m_id,
				attributeIndex,
				attribute.Count,
				static_cast<GLenum>(attribute.Type),
				static_cast<GLboolean>(attribute.IsNormalized),
				relativeOffset
			);
		}

		glVertexArrayAttribBinding(m_id, attributeIndex, bindingIndex);

		relativeOffset += GetDataTypeSizeInBytes(attribute.Type) * attribute.Count;
		++attributeIndex;
	}

	m_attributeCount = static_cast<uint32_t>(p_attributes.size());
}

void OpenSandbox::Buffers::VertexArray::ResetLayout()
{
	for (uint32_t i = 0; i < m_attributeCount; ++i)
	{
		glDisableVertexArrayAttrib(m_id, i);
	}

	m_attributeCount = 0;
}

void OpenSandbox::Buffers::VertexArray::Bind() const
{
	glBindVertexArray(m_id);
}

void OpenSandbox::Buffers::VertexArray::Unbind() const
{
	glBindVertexArray(0);
}

uint32_t OpenSandbox::Buffers::VertexArray::GetID() const
{
	return m_id;
}
