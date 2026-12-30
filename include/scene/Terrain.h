#ifndef TERRAIN_H
#define TERRAIN_H

#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "Texture.h"
#include "shaderClass.h"
#include "Camera.h"

class Terrain
{
public:
	Terrain(
		float width = 120.0f,
		float depth = 120.0f,
		int subdivisionsX = 120,
		int subdivisionsZ = 120,
		std::vector<Texture> textures = {}
	);

	void Draw(Shader& shader, Camera& camera);

	static float getHeightAt(float x, float z);

private:
	Mesh floorMesh;
};

#endif