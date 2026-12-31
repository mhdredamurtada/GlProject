#ifndef HOUSES_DISTRICT_H
#define HOUSES_DISTRICT_H

#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "Texture.h"
#include "shaderClass.h"
#include "Camera.h"

struct HousesDistrictTextures
{
	std::vector<Texture> pineapple;
	std::vector<Texture> rock;
	std::vector<Texture> road;
};

class HousesDistrict
{
public:
	HousesDistrict(
		glm::vec2 pineappleXZ = glm::vec2(4.5f, -10.0f),
		glm::vec2 rockXZ = glm::vec2(-6.0f, -10.0f),
		const HousesDistrictTextures& textures = {}
	);

	void Update(float deltaTime);
	void Draw(Shader& shader, Camera& camera);

	void ToggleDoor();
	bool IsDoorOpen() const;

private:
	glm::vec3 pineapplePos;
	glm::vec3 rockPos;

	Mesh pineappleWallPanel;
	Mesh pineappleMidBody;
	Mesh pineappleTopBody;
	Mesh pineappleCrownCap;
	Mesh pineappleLeaf;
	Mesh pineappleChimney;
	Mesh pineappleDoorFrameSide;
	Mesh pineappleDoorFrameTop;
	Mesh pineappleDoor;
	Mesh pineappleDoorHandle;
	Mesh portholeFrame;
	Mesh portholeGlass;

	Mesh interiorFloor;
	Mesh interiorRug;
	Mesh bedFrame;
	Mesh bedMattress;
	Mesh bedBlanket;
	Mesh bedPillow;
	Mesh tableTop;
	Mesh tableLeg;
	Mesh lampBase;
	Mesh lampShade;
	Mesh stoolMesh;

	Mesh rockDome;
	Mesh rockDoorstep;
	Mesh antennaPole;
	Mesh antennaCrossbar;
	Mesh antennaArrow;

	Mesh mainRoadSlab;
	Mesh steppingStone;

	bool doorOpen;
	float doorAngle;
	float vaneAngle;
};

#endif