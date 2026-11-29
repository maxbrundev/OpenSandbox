#include "OpenSandbox/Resources/Mesh.h"

#include <array>

#include "OpenSandbox/Data/VertexAttribute.h"

OpenSandbox::Resources::Mesh::Mesh(std::span<const OpenSandbox::Geometry::Vertex> p_vertices, std::span<const uint32_t> p_indices) :
m_vertexCount(static_cast<uint32_t>(p_vertices.size())),
m_indexCount(static_cast<uint32_t>(p_indices.size()))
{
	m_vertexBuffer.Allocate(p_vertices.size_bytes());
	m_vertexBuffer.Upload(p_vertices.data());

	m_indexBuffer.Allocate(p_indices.size_bytes());
	m_indexBuffer.Upload(p_indices.data());

	const std::array<OpenSandbox::Data::VertexAttribute, 3> layout =
	{
		OpenSandbox::Data::VertexAttribute{ OpenSandbox::Settings::EDataType::FLOAT, 3 },
		OpenSandbox::Data::VertexAttribute{ OpenSandbox::Settings::EDataType::FLOAT, 3 },
		OpenSandbox::Data::VertexAttribute{ OpenSandbox::Settings::EDataType::FLOAT, 2 }
	};

	m_vertexArray.SetLayout(layout, m_vertexBuffer, m_indexBuffer);
}

const OpenSandbox::Buffers::VertexArray& OpenSandbox::Resources::Mesh::GetVertexArray() const
{
	return m_vertexArray;
}

uint32_t OpenSandbox::Resources::Mesh::GetVertexCount() const
{
	return m_vertexCount;
}

uint32_t OpenSandbox::Resources::Mesh::GetIndexCount() const
{
	return m_indexCount;
}
