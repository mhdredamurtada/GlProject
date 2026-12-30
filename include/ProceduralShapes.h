#ifndef PROCEDURAL_SHAPES_H
#define PROCEDURAL_SHAPES_H

#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include "Mesh.h"

namespace ProceduralShapes
{
	Mesh CreateBox(
		float width,
		float height,
		float depth,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {},
		float uvScale = 1.0f
	);

	Mesh CreateCylinder(
		float radius,
		float height,
		int segments = 24,
		bool capped = true,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {}
	);

	Mesh CreateCylinder(
		float bottomRadius,
		float topRadius,
		float height,
		int segments = 24,
		bool capped = true,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {}
	);

	Mesh CreateSphere(
		float radius,
		int sectors = 24,
		int stacks = 16,
		bool hemisphere = false,
		bool capHemisphere = true,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {}
	);

	Mesh CreateCone(
		float radius,
		float height,
		int segments = 24,
		bool capped = true,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {}
	);

	Mesh CreateGrid(
		float width,
		float depth,
		int subdivisionsX = 1,
		int subdivisionsZ = 1,
		glm::vec3 color = glm::vec3(1.0f),
		std::vector<Texture> textures = {},
		std::function<float(float, float)> heightFunc = nullptr,
		float uvScale = 1.0f
	);
}

#endif