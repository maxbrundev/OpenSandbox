#pragma once

#include <cstdint>

#include "OpenSandbox/Data/BufferMemoryRange.h"
#include "OpenSandbox/Settings/EBufferUsage.h"
#include "OpenSandbox/Settings/EBufferType.h"

namespace OpenSandbox::Buffers
{
	class Buffer
	{
	public:
		Buffer(OpenSandbox::Settings::EBufferType p_type = OpenSandbox::Settings::EBufferType::UNKNOWN);
		~Buffer();

		Buffer(const Buffer& p_other) = delete;
		Buffer& operator=(const Buffer& p_other) = delete;

		uint64_t Allocate(uint64_t p_sizeInBytes, OpenSandbox::Settings::EBufferUsage p_usage = OpenSandbox::Settings::EBufferUsage::STATIC_DRAW);
		uint64_t AllocatePersistent(uint64_t p_sizeInBytes, bool p_readable = false);
		void Upload(const void* p_data);
		void Upload(const void* p_data, OpenSandbox::Data::BufferMemoryRange p_range);
		void Clear();

		void Read(void* p_data, OpenSandbox::Data::BufferMemoryRange p_range) const;

		void Bind() const;
		void Bind(OpenSandbox::Settings::EBufferType p_type) const;
		void BindIndexed(uint32_t p_index) const;
		void BindIndexed(OpenSandbox::Settings::EBufferType p_type, uint32_t p_index) const;
		void BindRange(uint32_t p_index, OpenSandbox::Data::BufferMemoryRange p_range) const;
		void BindRange(OpenSandbox::Settings::EBufferType p_type, uint32_t p_index, OpenSandbox::Data::BufferMemoryRange p_range) const;
		void Unbind() const;
		void Unbind(OpenSandbox::Settings::EBufferType p_type) const;

		bool IsValid() const;
		bool IsEmpty() const;
		bool IsPersistent() const;
		void* GetMappedData() const;
		uint64_t GetSize() const;
		uint32_t GetID() const;
		OpenSandbox::Settings::EBufferType GetType() const;

	protected:
		uint32_t m_id = 0;
		OpenSandbox::Settings::EBufferType m_type = OpenSandbox::Settings::EBufferType::UNKNOWN;
		uint64_t m_allocatedBytes = 0;
		void* m_mappedData = nullptr;
	};
}
