#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace OpenSandbox::Entities
{
	class Camera
	{
	public:
		void SetPosition(const glm::vec3& p_position);
		void SetTarget(const glm::vec3& p_target);
		void SetFOV(float p_fov);
		void SetClippingPlanes(float p_near, float p_far);

		const glm::vec3& GetPosition() const;
		const glm::vec3& GetTarget() const;
		float GetFOV() const;
		float GetNear() const;
		float GetFar() const;

		glm::mat4 GetViewMatrix() const;
		glm::mat4 GetProjectionMatrix(float p_aspectRatio) const;
		glm::mat4 GetViewProjectionMatrix(float p_aspectRatio) const;

	private:
		glm::vec3 m_position = glm::vec3(0.0f, 0.0f, 5.0f);
		glm::vec3 m_target = glm::vec3(0.0f);

		float m_fov = 60.0f;
		float m_near = 0.1f;
		float m_far = 200.0f;
	};
}
