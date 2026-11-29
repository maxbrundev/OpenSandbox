#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <OpenSandbox/Buffers/Framebuffer.h>
#include <OpenSandbox/Buffers/ShaderStorageBuffer.h>
#include <OpenSandbox/Buffers/VertexArray.h>
#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Entities/Camera.h>
#include <OpenSandbox/Resources/Mesh.h>
#include <OpenSandbox/Resources/Primitives.h>
#include <OpenSandbox/Resources/Shader.h>
#include <OpenSandbox/Resources/Sampler.h>
#include <OpenSandbox/Resources/Texture2D.h>

#include "Sandbox/Light.h"
#include "Sandbox/SceneObject.h"

namespace Sandbox::Experiments
{
	class DeferredExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		DeferredExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnResize(uint32_t p_width, uint32_t p_height) override;
		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		std::shared_ptr<OpenSandbox::Resources::Texture2D> CreateTarget(OpenSandbox::Settings::EInternalFormat p_format, const std::string& p_debugName);

		void DrawGeometry(const glm::mat4& p_viewProjection);
		void DrawLighting();
		void DrawLights(const glm::mat4& p_viewProjection);

	private:
		static constexpr int32_t CUBES_PER_SIDE = 7;
		static constexpr int32_t MAX_LIGHT_COUNT = 64;

		std::unique_ptr<OpenSandbox::Resources::Mesh> m_cube;
		std::unique_ptr<OpenSandbox::Resources::Mesh> m_plane;
		std::vector<SceneObject> m_objects;

		std::vector<Light> m_lights;
		OpenSandbox::Buffers::ShaderStorageBuffer m_lightBuffer;

		std::shared_ptr<OpenSandbox::Resources::Texture2D> m_position;
		std::shared_ptr<OpenSandbox::Resources::Texture2D> m_normal;
		std::shared_ptr<OpenSandbox::Resources::Texture2D> m_albedo;
		std::shared_ptr<OpenSandbox::Resources::Texture2D> m_depth;
		OpenSandbox::Resources::Sampler m_sampler;
		OpenSandbox::Buffers::Framebuffer m_gBuffer;

		OpenSandbox::Buffers::VertexArray m_fullscreenVertexArray;

		OpenSandbox::Resources::Shader m_geometryShader;
		OpenSandbox::Resources::Shader m_lightingShader;
		OpenSandbox::Resources::Shader m_lightShader;

		OpenSandbox::Entities::Camera m_camera;

		float m_time = 0.0f;

		int m_lightCount = 32;
		int m_displayMode = 0;
	};
}
