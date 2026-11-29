#include "OpenSandbox/Resources/Primitives.h"

#include <array>
#include <vector>

#include <glm/geometric.hpp>

namespace
{
	void AddQuad(std::vector<OpenSandbox::Geometry::Vertex>& p_vertices, std::vector<uint32_t>& p_indices, const glm::vec3& p_center, const glm::vec3& p_normal, const glm::vec3& p_up, float p_halfSize)
	{
		const glm::vec3 right = glm::cross(p_up, p_normal) * p_halfSize;
		const glm::vec3 up = p_up * p_halfSize;

		const uint32_t firstIndex = static_cast<uint32_t>(p_vertices.size());

		p_vertices.push_back({ p_center - right - up, p_normal, glm::vec2(0.0f, 0.0f) });
		p_vertices.push_back({ p_center + right - up, p_normal, glm::vec2(1.0f, 0.0f) });
		p_vertices.push_back({ p_center + right + up, p_normal, glm::vec2(1.0f, 1.0f) });
		p_vertices.push_back({ p_center - right + up, p_normal, glm::vec2(0.0f, 1.0f) });

		p_indices.push_back(firstIndex);
		p_indices.push_back(firstIndex + 1);
		p_indices.push_back(firstIndex + 2);
		p_indices.push_back(firstIndex);
		p_indices.push_back(firstIndex + 2);
		p_indices.push_back(firstIndex + 3);
	}
}

std::unique_ptr<OpenSandbox::Resources::Mesh> OpenSandbox::Resources::Primitives::CreateCube()
{
	const std::array<std::pair<glm::vec3, glm::vec3>, 6> faces =
	{
		std::pair{ glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) },
		std::pair{ glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f) },
		std::pair{ glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f) },
		std::pair{ glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f) },
		std::pair{ glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f) },
		std::pair{ glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f) }
	};

	std::vector<OpenSandbox::Geometry::Vertex> vertices;
	std::vector<uint32_t> indices;

	for (const auto& [normal, up] : faces)
	{
		AddQuad(vertices, indices, normal * 0.5f, normal, up, 0.5f);
	}

	return std::make_unique<Mesh>(vertices, indices);
}

std::unique_ptr<OpenSandbox::Resources::Mesh> OpenSandbox::Resources::Primitives::CreatePlane(float p_size)
{
	std::vector<OpenSandbox::Geometry::Vertex> vertices;
	std::vector<uint32_t> indices;

	AddQuad(vertices, indices, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), p_size * 0.5f);

	return std::make_unique<Mesh>(vertices, indices);
}
