#pragma once

#include <cstdint>
#include <span>

#include "OpenSandbox/Buffers/IndexBuffer.h"
#include "OpenSandbox/Buffers/VertexArray.h"
#include "OpenSandbox/Buffers/VertexBuffer.h"
#include "OpenSandbox/Geometry/Vertex.h"

namespace OpenSandbox::Resources
{
	class Mesh final
	{
	public:
		Mesh(std::span<const OpenSandbox::Geometry::Vertex> p_vertices, std::span<const uint32_t> p_indices);
		~Mesh() = default;

		Mesh(const Mesh& p_other) = delete;
		Mesh& operator=(const Mesh& p_other) = delete;

		const OpenSandbox::Buffers::VertexArray& GetVertexArray() const;

		uint32_t GetVertexCount() const;
		uint32_t GetIndexCount() const;

	private:
		OpenSandbox::Buffers::VertexBuffer m_vertexBuffer;
		OpenSandbox::Buffers::IndexBuffer m_indexBuffer;
		OpenSandbox::Buffers::VertexArray m_vertexArray;

		uint32_t m_vertexCount;
		uint32_t m_indexCount;
	};
}
