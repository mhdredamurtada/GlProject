#include "scene/HousesDistrict.h"
#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

HousesDistrict::HousesDistrict(
	glm::vec2 pineappleXZ,
	glm::vec2 rockXZ,
	const HousesDistrictTextures& textures
)
	: pineapplePos(pineappleXZ.x, Terrain::getHeightAt(pineappleXZ.x, pineappleXZ.y), pineappleXZ.y),
	  rockPos(rockXZ.x, Terrain::getHeightAt(rockXZ.x, rockXZ.y), rockXZ.y),
	  pineappleWallPanel(ProceduralShapes::CreateBox(1.72f, 3.15f, 0.30f, glm::vec3(0.95f, 0.58f, 0.12f), textures.pineapple)),
	  pineappleMidBody(ProceduralShapes::CreateCylinder(3.22f, 2.85f, 2.25f, 20, true, glm::vec3(0.95f, 0.58f, 0.12f), textures.pineapple)),
	  pineappleTopBody(ProceduralShapes::CreateCylinder(2.85f, 1.55f, 1.75f, 20, true, glm::vec3(0.93f, 0.54f, 0.10f), textures.pineapple)),
	  pineappleCrownCap(ProceduralShapes::CreateCylinder(1.55f, 0.55f, 0.55f, 16, true, glm::vec3(0.88f, 0.48f, 0.08f), textures.pineapple)),
	  pineappleLeaf(ProceduralShapes::CreateCone(0.46f, 2.35f, 10, true, glm::vec3(0.16f, 0.68f, 0.24f))),
	  pineappleChimney(ProceduralShapes::CreateCylinder(0.28f, 1.45f, 14, true, glm::vec3(0.48f, 0.54f, 0.60f))),
	  pineappleDoorFrameSide(ProceduralShapes::CreateBox(0.22f, 3.05f, 0.42f, glm::vec3(0.42f, 0.50f, 0.58f))),
	  pineappleDoorFrameTop(ProceduralShapes::CreateBox(2.05f, 0.28f, 0.44f, glm::vec3(0.42f, 0.50f, 0.58f))),
	  pineappleDoor(ProceduralShapes::CreateBox(1.56f, 2.90f, 0.16f, glm::vec3(0.22f, 0.52f, 0.78f))),
	  pineappleDoorHandle(ProceduralShapes::CreateSphere(0.11f, 12, 10, false, true, glm::vec3(0.88f, 0.76f, 0.24f))),
	  portholeFrame(ProceduralShapes::CreateCylinder(0.62f, 0.22f, 18, true, glm::vec3(0.44f, 0.52f, 0.60f))),
	  portholeGlass(ProceduralShapes::CreateCylinder(0.48f, 0.26f, 18, true, glm::vec3(0.35f, 0.80f, 0.96f))),
	  interiorFloor(ProceduralShapes::CreateCylinder(3.05f, 0.14f, 20, true, glm::vec3(0.58f, 0.44f, 0.28f))),
	  interiorRug(ProceduralShapes::CreateCylinder(1.10f, 0.04f, 18, true, glm::vec3(0.22f, 0.66f, 0.62f))),
	  bedFrame(ProceduralShapes::CreateBox(1.20f, 0.34f, 1.80f, glm::vec3(0.46f, 0.30f, 0.18f))),
	  bedMattress(ProceduralShapes::CreateBox(1.12f, 0.24f, 1.72f, glm::vec3(0.92f, 0.92f, 0.88f))),
	  bedBlanket(ProceduralShapes::CreateBox(1.14f, 0.12f, 1.15f, glm::vec3(0.20f, 0.58f, 0.82f))),
	  bedPillow(ProceduralShapes::CreateBox(0.84f, 0.16f, 0.40f, glm::vec3(0.96f, 0.94f, 0.82f))),
	  tableTop(ProceduralShapes::CreateCylinder(0.68f, 0.10f, 16, true, glm::vec3(0.64f, 0.42f, 0.24f))),
	  tableLeg(ProceduralShapes::CreateCylinder(0.12f, 0.86f, 12, true, glm::vec3(0.48f, 0.30f, 0.16f))),
	  lampBase(ProceduralShapes::CreateCylinder(0.14f, 0.30f, 12, true, glm::vec3(0.82f, 0.72f, 0.24f))),
	  lampShade(ProceduralShapes::CreateCone(0.30f, 0.34f, 14, true, glm::vec3(0.98f, 0.88f, 0.48f))),
	  stoolMesh(ProceduralShapes::CreateCylinder(0.28f, 0.52f, 14, true, glm::vec3(0.76f, 0.34f, 0.22f))),
	  rockDome(ProceduralShapes::CreateSphere(3.15f, 24, 14, true, true, glm::vec3(0.46f, 0.32f, 0.24f), textures.rock)),
	  rockDoorstep(ProceduralShapes::CreateBox(1.40f, 0.12f, 0.90f, glm::vec3(0.56f, 0.54f, 0.48f))),
	  antennaPole(ProceduralShapes::CreateCylinder(0.08f, 1.65f, 12, true, glm::vec3(0.78f, 0.66f, 0.22f))),
	  antennaCrossbar(ProceduralShapes::CreateBox(1.25f, 0.09f, 0.09f, glm::vec3(0.78f, 0.66f, 0.22f))),
	  antennaArrow(ProceduralShapes::CreateCone(0.16f, 0.38f, 10, true, glm::vec3(0.86f, 0.26f, 0.18f))),
	  mainRoadSlab(ProceduralShapes::CreateBox(22.0f, 0.10f, 2.4f, glm::vec3(0.60f, 0.58f, 0.52f), textures.road)),
	  steppingStone(ProceduralShapes::CreateBox(1.25f, 0.10f, 0.72f, glm::vec3(0.64f, 0.62f, 0.56f), textures.road)),
	  doorOpen(true),
	  doorAngle(1.65f),
	  vaneAngle(0.0f)
{
}

void HousesDistrict::ToggleDoor()
{
	doorOpen = !doorOpen;
}

bool HousesDistrict::IsDoorOpen() const
{
	return doorOpen;
}

void HousesDistrict::Update(float deltaTime)
{
	float targetAngle = doorOpen ? 1.65f : 0.0f;
	float speed = 3.2f;

	if (doorAngle < targetAngle)
	{
		doorAngle = std::min(targetAngle, doorAngle + speed * deltaTime);
	}
	else if (doorAngle > targetAngle)
	{
		doorAngle = std::max(targetAngle, doorAngle - speed * deltaTime);
	}

	vaneAngle += 0.9f * deltaTime;
	if (vaneAngle > 6.2831853f)
	{
		vaneAngle -= 6.2831853f;
	}
}

void HousesDistrict::Draw(Shader& shader, Camera& camera)
{
	glm::mat4 pineappleRoot = glm::translate(glm::mat4(1.0f), pineapplePos);

	const int wallSegments = 12;
	const float wallRadius = 3.08f;
	const float twoPi = 6.2831853f;

	for (int i = 1; i < wallSegments; ++i)
	{
		float theta = (static_cast<float>(i) / static_cast<float>(wallSegments)) * twoPi;
		float px = wallRadius * std::sin(theta);
		float pz = wallRadius * std::cos(theta);

		glm::mat4 panelModel = glm::translate(pineappleRoot, glm::vec3(px, 1.575f, pz));
		panelModel = glm::rotate(panelModel, theta, glm::vec3(0.0f, 1.0f, 0.0f));
		pineappleWallPanel.Draw(shader, camera, panelModel);
	}

	pineappleMidBody.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 4.22f, 0.0f)));
	pineappleTopBody.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 6.20f, 0.0f)));
	pineappleCrownCap.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 7.35f, 0.0f)));

	for (int i = 0; i < 8; ++i)
	{
		float angle = (static_cast<float>(i) / 8.0f) * twoPi;
		glm::mat4 leafModel = glm::translate(pineappleRoot, glm::vec3(0.0f, 7.45f, 0.0f));
		leafModel = glm::rotate(leafModel, angle, glm::vec3(0.0f, 1.0f, 0.0f));
		leafModel = glm::rotate(leafModel, glm::radians(38.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		leafModel = glm::translate(leafModel, glm::vec3(0.0f, 1.05f, 0.0f));
		pineappleLeaf.Draw(shader, camera, leafModel);
	}

	for (int i = 0; i < 5; ++i)
	{
		float angle = (static_cast<float>(i) / 5.0f) * twoPi + 0.35f;
		glm::mat4 innerLeaf = glm::translate(pineappleRoot, glm::vec3(0.0f, 7.65f, 0.0f));
		innerLeaf = glm::rotate(innerLeaf, angle, glm::vec3(0.0f, 1.0f, 0.0f));
		innerLeaf = glm::rotate(innerLeaf, glm::radians(16.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		innerLeaf = glm::translate(innerLeaf, glm::vec3(0.0f, 1.15f, 0.0f));
		pineappleLeaf.Draw(shader, camera, innerLeaf);
	}

	glm::mat4 chimneyModel = glm::translate(pineappleRoot, glm::vec3(2.55f, 5.55f, 0.0f));
	chimneyModel = glm::rotate(chimneyModel, glm::radians(-22.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	pineappleChimney.Draw(shader, camera, chimneyModel);

	pineappleDoorFrameSide.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(-0.88f, 1.52f, 3.04f)));
	pineappleDoorFrameSide.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.88f, 1.52f, 3.04f)));
	pineappleDoorFrameTop.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 3.06f, 3.04f)));

	glm::mat4 doorPivot = glm::translate(pineappleRoot, glm::vec3(-0.78f, 1.46f, 3.04f));
	doorPivot = glm::rotate(doorPivot, -doorAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 doorModel = glm::translate(doorPivot, glm::vec3(0.78f, 0.0f, 0.0f));
	pineappleDoor.Draw(shader, camera, doorModel);
	pineappleDoorHandle.Draw(shader, camera, glm::translate(doorModel, glm::vec3(0.55f, -0.05f, 0.14f)));

	const float windowAngles[2] = { -0.45f, 0.45f };
	for (int i = 0; i < 2; ++i)
	{
		float a = windowAngles[i];
		float wx = 2.98f * std::sin(a);
		float wz = 2.98f * std::cos(a);
		glm::mat4 winModel = glm::translate(pineappleRoot, glm::vec3(wx, 4.35f, wz));
		winModel = glm::rotate(winModel, a, glm::vec3(0.0f, 1.0f, 0.0f));
		winModel = glm::rotate(winModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		portholeFrame.Draw(shader, camera, winModel);
		portholeGlass.Draw(shader, camera, winModel);
	}

	interiorFloor.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 0.07f, 0.0f)));
	interiorRug.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.0f, 0.16f, 0.25f)));

	bedFrame.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(-1.35f, 0.31f, -1.05f)));
	bedMattress.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(-1.35f, 0.60f, -1.05f)));
	bedBlanket.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(-1.35f, 0.74f, -0.78f)));
	bedPillow.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(-1.35f, 0.78f, -1.62f)));

	tableLeg.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(1.35f, 0.57f, -0.85f)));
	tableTop.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(1.35f, 1.04f, -0.85f)));
	lampBase.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(1.35f, 1.24f, -0.85f)));
	lampShade.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(1.35f, 1.54f, -0.85f)));
	stoolMesh.Draw(shader, camera, glm::translate(pineappleRoot, glm::vec3(0.95f, 0.40f, 0.25f)));

	glm::mat4 rockRoot = glm::translate(glm::mat4(1.0f), rockPos);
	rockDome.Draw(shader, camera, rockRoot);
	rockDoorstep.Draw(shader, camera, glm::translate(rockRoot, glm::vec3(0.0f, 0.06f, 3.45f)));

	antennaPole.Draw(shader, camera, glm::translate(rockRoot, glm::vec3(0.0f, 3.85f, 0.0f)));
	glm::mat4 vaneRoot = glm::translate(rockRoot, glm::vec3(0.0f, 4.45f, 0.0f));
	vaneRoot = glm::rotate(vaneRoot, vaneAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	antennaCrossbar.Draw(shader, camera, vaneRoot);
	glm::mat4 arrowModel = glm::translate(vaneRoot, glm::vec3(0.75f, 0.0f, 0.0f));
	arrowModel = glm::rotate(arrowModel, glm::radians(-90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	antennaArrow.Draw(shader, camera, arrowModel);

	float roadX = (pineapplePos.x + rockPos.x) * 0.5f;
	float roadZ = std::max(pineapplePos.z, rockPos.z) + 6.2f;
	float roadY = Terrain::getHeightAt(roadX, roadZ) + 0.05f;
	mainRoadSlab.Draw(shader, camera, glm::translate(glm::mat4(1.0f), glm::vec3(roadX, roadY, roadZ)));

	for (int i = 0; i < 3; ++i)
	{
		float sz = pineapplePos.z + 3.85f + static_cast<float>(i) * 0.92f;
		float py = Terrain::getHeightAt(pineapplePos.x, sz) + 0.06f;
		steppingStone.Draw(shader, camera, glm::translate(glm::mat4(1.0f), glm::vec3(pineapplePos.x, py, sz)));

		float rz = rockPos.z + 4.35f + static_cast<float>(i) * 0.72f;
		float ry = Terrain::getHeightAt(rockPos.x, rz) + 0.06f;
		steppingStone.Draw(shader, camera, glm::translate(glm::mat4(1.0f), glm::vec3(rockPos.x, ry, rz)));
	}
}