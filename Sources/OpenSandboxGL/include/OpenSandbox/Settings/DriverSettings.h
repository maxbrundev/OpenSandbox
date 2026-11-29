#pragma once

#include "OpenSandbox/Data/PipelineState.h"

namespace OpenSandbox::Settings
{
	struct DriverSettings
	{
		bool DebugMode = false;

		OpenSandbox::Data::PipelineState DefaultPipelineState{};
	};
}
