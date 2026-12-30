#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <cmath>
#include <algorithm>

Terrain::Terrain(
	float width,
	float depth,
	int subdivisionsX,
	int subdivisionsZ,
	std::vector<Texture> textures
)
	: floorMesh(
		ProceduralShapes::CreateGrid(
			width,
			depth,
			subdivisionsX,
			subdivisionsZ,
			glm::vec3(0.76f, 0.70f, 0.50f),
			textures,
			Terrain::getHeightAt,
			12.0f
		)
	)
{
}

float Terrain::getHeightAt(float x, float z)
{
	float dist = std::sqrt(x * x + z * z);
	float t = std::clamp((dist - 28.0f) / 14.0f, 0.0f, 1.0f);
	float blend = t * t * (3.0f - 2.0f * t);

	float hills = 2.2f * std::sin(x * 0.07f) * std::cos(z * 0.07f)
		+ 1.1f * std::sin(x * 0.15f + z * 0.12f);

	float dx1 = x + 44.0f;
	float dz1 = z - 38.0f;
	float trench1 = -7.5f * std::exp(-(dx1 * dx1 + dz1 * dz1) / 180.0f);

	float dx2 = x - 46.0f;
	float dz2 = z + 42.0f;
	float trench2 = -8.5f * std::exp(-(dx2 * dx2 + dz2 * dz2) / 210.0f);

	return blend * hills + trench1 + trench2;
}

void Terrain::Draw(Shader& shader, Camera& camera)
{
	floorMesh.Draw(shader, camera);
}