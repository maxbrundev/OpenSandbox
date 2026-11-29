#pragma once

#include <cstdint>

#include "OpenSandbox/Settings/EBlendingFactor.h"
#include "OpenSandbox/Settings/EBlendingEquation.h"
#include "OpenSandbox/Settings/EComparisonAlgorithm.h"
#include "OpenSandbox/Settings/ECullFace.h"
#include "OpenSandbox/Settings/EFrontFace.h"
#include "OpenSandbox/Settings/EOperation.h"
#include "OpenSandbox/Settings/ERasterizationMode.h"

namespace OpenSandbox::Data
{
	struct ColorWritingMask
	{
		bool R = true;
		bool G = true;
		bool B = true;
		bool A = true;

		bool operator==(const ColorWritingMask&) const = default;
	};

	struct PipelineState
	{
		Settings::ERasterizationMode RasterizationMode = Settings::ERasterizationMode::FILL;
		Settings::ECullFace CullFace = Settings::ECullFace::BACK;
		Settings::EFrontFace FrontFace = Settings::EFrontFace::CCW;
		Settings::EComparisonAlgorithm DepthFunc = Settings::EComparisonAlgorithm::LESS;
		Settings::EComparisonAlgorithm StencilFuncOp = Settings::EComparisonAlgorithm::ALWAYS;
		Settings::EOperation StencilOpFail = Settings::EOperation::KEEP;
		Settings::EOperation DepthOpFail = Settings::EOperation::KEEP;
		Settings::EOperation BothOpPass = Settings::EOperation::KEEP;
		Settings::EBlendingFactor BlendingSrcFactor = Settings::EBlendingFactor::SRC_ALPHA;
		Settings::EBlendingFactor BlendingDestFactor = Settings::EBlendingFactor::ONE_MINUS_SRC_ALPHA;
		Settings::EBlendingEquation BlendingEquation = Settings::EBlendingEquation::FUNC_ADD;

		ColorWritingMask ColorWritingMask{};

		float LineWidth = 1.0f;
		float PolygonOffsetFactor = 0.0f;
		float PolygonOffsetUnits = 0.0f;
		float PolygonOffsetClamp = 0.0f;

		uint8_t StencilFuncRef = 0x00;
		uint8_t StencilFuncMask = 0xFF;
		uint8_t StencilWriteMask = 0xFF;

		bool Blending = false;
		bool Culling = true;
		bool DepthTest = true;
		bool DepthWriting = true;
		bool Dither = false;
		bool MultiSample = true;
		bool PolygonOffsetFill = false;
		bool SampleAlphaToCoverage = false;
		bool ScissorTest = false;
		bool StencilTest = false;

		bool operator==(const PipelineState&) const = default;
	};
}
