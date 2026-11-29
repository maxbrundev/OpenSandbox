#pragma once

#include <string_view>

#include "OpenSandbox/Debug/ELogLevel.h"

#define OPENSANDBOX_LOG(p_message) OpenSandbox::Debug::Logger::Log(p_message, OpenSandbox::Debug::ELogLevel::LOG_DEFAULT)
#define OPENSANDBOX_LOG_INFO(p_message) OpenSandbox::Debug::Logger::Log(p_message, OpenSandbox::Debug::ELogLevel::LOG_INFO)
#define OPENSANDBOX_LOG_WARNING(p_message) OpenSandbox::Debug::Logger::Log(p_message, OpenSandbox::Debug::ELogLevel::LOG_WARNING)
#define OPENSANDBOX_LOG_ERROR(p_message) OpenSandbox::Debug::Logger::Log(p_message, OpenSandbox::Debug::ELogLevel::LOG_ERROR)

namespace OpenSandbox::Debug
{
	class Logger
	{
	public:
		Logger() = delete;

		static void Log(std::string_view p_message, ELogLevel p_level = ELogLevel::LOG_DEFAULT);
	};
}
