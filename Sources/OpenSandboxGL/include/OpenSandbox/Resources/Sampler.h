#pragma once

#include <cstdint>

#include "OpenSandbox/Data/SamplerDescriptor.h"

namespace OpenSandbox::Resources
{
	class Sampler final
	{
	public:
		Sampler(const OpenSandbox::Data::SamplerDescriptor& p_descriptor = OpenSandbox::Data::SamplerDescriptor{});
		~Sampler();

		Sampler(const Sampler& p_other) = delete;
		Sampler& operator=(const Sampler& p_other) = delete;

		void Bind(uint32_t p_slot = 0) const;
		void Unbind(uint32_t p_slot = 0) const;

		uint32_t GetID() const;
		const OpenSandbox::Data::SamplerDescriptor& GetDescriptor() const;

	private:
		uint32_t m_id = 0;

		const OpenSandbox::Data::SamplerDescriptor m_descriptor;
	};
}
