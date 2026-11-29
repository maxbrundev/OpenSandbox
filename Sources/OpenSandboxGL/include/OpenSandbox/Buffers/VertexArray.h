#pragma once

#include <cstdint>

#include "OpenSandbox/Buffers/IndexBuffer.h"
#include "OpenSandbox/Buffers/VertexBuffer.h"
#include "OpenSandbox/Settings/EDataType.h"
#include "OpenSandbox/Data/VertexAttribute.h"

namespace OpenSandbox::Buffers
{
	class VertexArray final
	{
	public:
		VertexArray();
		~VertexArray();

		VertexArray(const VertexArray& p_other) = delete;
		VertexArray& operator=(const VertexArray& p_other) = delete;

		bool IsValid() const;

		void SetLayout(OpenSandbox::Data::VertexAttributeLayout p_attributes, VertexBuffer& p_vertexBuffer, IndexBuffer& p_indexBuffer);
		void SetLayout(OpenSandbox::Data::VertexAttributeLayout p_attributes, VertexBuffer& p_vertexBuffer);
		void ResetLayout();

		void Bind() const;
		void Unbind() const;

		uint32_t GetID() const;

	private:
		uint32_t m_id = 0;
		uint32_t m_attributeCount = 0;
	};
}
