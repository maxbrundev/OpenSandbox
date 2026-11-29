#pragma once

#include <memory>
#include <string>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <OpenSandbox/Buffers/Framebuffer.h>
#include <OpenSandbox/Core/AExperiment.h>
#include <OpenSandbox/Entities/Camera.h>
#include <OpenSandbox/Resources/Mesh.h>
#include <OpenSandbox/Resources/Primitives.h>
#include <OpenSandbox/Resources/Shader.h>
#include <OpenSandbox/Resources/Sampler.h>
#include <OpenSandbox/Resources/Texture2D.h>

#include "Sandbox/SceneObject.h"

namespace Sandbox::Experiments
{
	class ShadowsExperiment final : public OpenSandbox::Core::AExperiment
	{
	public:
		ShadowsExperiment(const OpenSandbox::Core::SandboxContext& p_context);

		void OnUpdate(float p_deltaTime) override;
		void OnRender() override;
		void OnRenderUI() override;

	private:
		void AddCube(const glm::vec3& p_position, const glm::vec3& p_scale, const glm::vec3& p_color);

		void DrawShadowMap(const glm::mat4& p_lightViewProjection);
		void DrawScene(const glm::mat4& p_lightViewProjection, const glm::vec3& p_lightDirection);

	private:
		static constexpr uint32_t SHADOW_MAP_SIZE = 2048;

		std::unique_ptr<OpenSandbox::Resources::Mesh> m_cube;
		std::unique_ptr<OpenSandbox::Resources::Mesh> m_plane;
		std::vector<SceneObject> m_objects;

		std::shared_ptr<OpenSandbox::Resources::Texture2D> m_shadowMap;
		OpenSandbox::Resources::Sampler m_shadowSampler;
		OpenSandbox::Buffers::Framebuffer m_shadowFramebuffer;

		OpenSandbox::Resources::Shader m_depthShader;
		OpenSandbox::Resources::Shader m_sceneShader;

		OpenSandbox::Entities::Camera m_camera;

		float m_lightAngle = 0.6f;
		float m_lightSpeed = 0.3f;

		float m_polygonOffsetFactor = 2.0f;
		float m_polygonOffsetUnits = 4.0f;
		float m_polygonOffsetClamp = 0.002f;

		bool m_usePolygonOffset = true;
		bool m_useClamp = true;
	};
}
