#include <cstdlib>
#include <string>

#include "OpenSandbox/Debug/Assertion.h"
#include "OpenSandbox/Debug/Logger.h"

void OpenSandbox::Debug::Assert(const char* p_expression, std::string_view p_message, const std::source_location& p_location)
{
	std::string output = "Assertion failed: ";
	output += p_expression;
	output += "\n  Message:  ";
	output.append(p_message);
	output += "\n  File:     ";
	output += p_location.file_name();
	output += "\n  Function: ";
	output += p_location.function_name();
	output += "\n  Line:     ";
	output += std::to_string(p_location.line());

	OpenSandbox::Debug::Logger::Log(output, ELogLevel::LOG_ERROR);
	std::abort();
}
