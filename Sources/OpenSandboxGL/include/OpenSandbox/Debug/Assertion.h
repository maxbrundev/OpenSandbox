#pragma once

#include <source_location>
#include <string_view>

#ifdef NDEBUG
#define OPENSANDBOX_ASSERT(p_condition, p_message) static_cast<void>(0)
#else
#define OPENSANDBOX_ASSERT(p_condition, p_message) \
	(static_cast<bool>(p_condition) \
		? static_cast<void>(0) \
		: OpenSandbox::Debug::Assert(#p_condition, p_message, std::source_location::current()))
#endif

namespace OpenSandbox::Debug
{
	void Assert(const char* p_expression, std::string_view p_message, const std::source_location& p_location);
}
