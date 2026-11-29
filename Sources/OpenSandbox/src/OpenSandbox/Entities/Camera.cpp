#include "OpenSandbox/Entities/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

void OpenSandbox::Entities::Camera::SetPosition(const glm::vec3& p_position)
{
	m_position = p_position;
}

void OpenSandbox::Entities::Camera::SetTarget(const glm::vec3& p_target)
{
	m_target = p_target;
}

void OpenSandbox::Entities::Camera::SetFOV(float p_fov)
{
	m_fov = p_fov;
}

void OpenSandbox::Entities::Camera::SetClippingPlanes(float p_near, float p_far)
{
	m_near = p_near;
	m_far = p_far;
}

const glm::vec3& OpenSandbox::Entities::Camera::GetPosition() const
{
	return m_position;
}

const glm::vec3& OpenSandbox::Entities::Camera::GetTarget() const
{
	return m_target;
}

float OpenSandbox::Entities::Camera::GetFOV() const
{
	return m_fov;
}

float OpenSandbox::Entities::Camera::GetNear() const
{
	return m_near;
}

float OpenSandbox::Entities::Camera::GetFar() const
{
	return m_far;
}

glm::mat4 OpenSandbox::Entities::Camera::GetViewMatrix() const
{
	return glm::lookAt(m_position, m_target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 OpenSandbox::Entities::Camera::GetProjectionMatrix(float p_aspectRatio) const
{
	return glm::perspective(glm::radians(m_fov), p_aspectRatio, m_near, m_far);
}

glm::mat4 OpenSandbox::Entities::Camera::GetViewProjectionMatrix(float p_aspectRatio) const
{
	return GetProjectionMatrix(p_aspectRatio) * GetViewMatrix();
}
