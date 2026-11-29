#include <iostream>

#include "OpenSandbox/Debug/Logger.h"

namespace
{
	constexpr const char* GetLevelPrefix(OpenSandbox::Debug::ELogLevel p_level)
	{
		switch (p_level)
		{
		case OpenSandbox::Debug::ELogLevel::LOG_INFO: return "[INFO] ";
		case OpenSandbox::Debug::ELogLevel::LOG_WARNING: return "[WARNING] ";
		case OpenSandbox::Debug::ELogLevel::LOG_ERROR: return "[ERROR] ";
		default: return "";
		}
	}

	std::ostream& GetOutputStream(OpenSandbox::Debug::ELogLevel p_level)
	{
		return p_level == OpenSandbox::Debug::ELogLevel::LOG_ERROR ? std::cerr : std::cout;
	}
}

void OpenSandbox::Debug::Logger::Log(std::string_view p_message, ELogLevel p_level)
{
	GetOutputStream(p_level) << GetLevelPrefix(p_level) << p_message << '\n';
}
