#include "scene/KrustyKrab.h"
#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

KrustyKrab::KrustyKrab(float x, float z, float yawDegrees)
	: basePosition(x, Terrain::getHeightAt(x, z), z),
	  yawAngle(glm::radians(yawDegrees)),
	  floorSlab(ProceduralShapes::CreateBox(12.2f, 0.22f, 9.2f, glm::vec3(0.56f, 0.40f, 0.24f))),
	  backWall(ProceduralShapes::CreateBox(12.0f, 4.6f, 0.30f, glm::vec3(0.52f, 0.35f, 0.20f))),
	  sideWall(ProceduralShapes::CreateBox(0.30f, 4.6f, 9.0f, glm::vec3(0.50f, 0.34f, 0.19f))),
	  frontPillar(ProceduralShapes::CreateBox(0.38f, 4.6f, 0.38f, glm::vec3(0.42f, 0.27f, 0.15f))),
	  frontWainscot(ProceduralShapes::CreateBox(4.1f, 0.90f, 0.32f, glm::vec3(0.54f, 0.36f, 0.20f))),
	  frontTopBeam(ProceduralShapes::CreateBox(12.2f, 0.65f, 0.40f, glm::vec3(0.44f, 0.29f, 0.16f))),
	  windowMullion(ProceduralShapes::CreateBox(0.12f, 3.15f, 0.16f, glm::vec3(0.38f, 0.24f, 0.13f))),
	  roofSlat(ProceduralShapes::CreateBox(12.5f, 0.24f, 1.38f, glm::vec3(0.48f, 0.31f, 0.17f))),
	  roofEndPanel(ProceduralShapes::CreateBox(0.26f, 1.15f, 6.6f, glm::vec3(0.46f, 0.30f, 0.16f))),
	  chimneyPipe(ProceduralShapes::CreateCylinder(0.36f, 2.2f, 16, true, glm::vec3(0.36f, 0.38f, 0.42f))),
	  flagRed(ProceduralShapes::CreateBox(0.65f, 0.52f, 0.06f, glm::vec3(0.86f, 0.20f, 0.18f))),
	  flagYellow(ProceduralShapes::CreateBox(0.65f, 0.52f, 0.06f, glm::vec3(0.95f, 0.80f, 0.16f))),
	  flagBlue(ProceduralShapes::CreateBox(0.65f, 0.52f, 0.06f, glm::vec3(0.18f, 0.46f, 0.86f))),
	  flagWhite(ProceduralShapes::CreateBox(0.65f, 0.52f, 0.06f, glm::vec3(0.94f, 0.94f, 0.92f))),
	  doorPanel(ProceduralShapes::CreateBox(1.42f, 2.95f, 0.14f, glm::vec3(0.46f, 0.30f, 0.17f))),
	  doorHandle(ProceduralShapes::CreateSphere(0.09f, 12, 10, false, true, glm::vec3(0.88f, 0.76f, 0.22f))),
	  glassWindow(ProceduralShapes::CreateBox(3.96f, 3.10f, 0.08f, glm::vec3(0.55f, 0.86f, 0.96f))),
	  doorGlass(ProceduralShapes::CreateBox(0.92f, 1.35f, 0.16f, glm::vec3(0.55f, 0.86f, 0.96f))),
	  boatCounterBody(ProceduralShapes::CreateBox(1.55f, 1.15f, 3.20f, glm::vec3(0.48f, 0.30f, 0.16f))),
	  boatCounterBow(ProceduralShapes::CreateCone(0.82f, 1.35f, 12, true, glm::vec3(0.44f, 0.27f, 0.14f))),
	  counterTop(ProceduralShapes::CreateBox(1.70f, 0.12f, 3.35f, glm::vec3(0.68f, 0.48f, 0.28f))),
	  cashRegisterBase(ProceduralShapes::CreateBox(0.58f, 0.34f, 0.48f, glm::vec3(0.32f, 0.36f, 0.40f))),
	  cashRegisterScreen(ProceduralShapes::CreateBox(0.42f, 0.26f, 0.12f, glm::vec3(0.20f, 0.78f, 0.46f))),
	  kitchenPartitionLeft(ProceduralShapes::CreateBox(4.3f, 4.2f, 0.22f, glm::vec3(0.58f, 0.42f, 0.26f))),
	  kitchenPartitionRight(ProceduralShapes::CreateBox(2.5f, 4.2f, 0.22f, glm::vec3(0.58f, 0.42f, 0.26f))),
	  kitchenPartitionBottom(ProceduralShapes::CreateBox(2.8f, 1.25f, 0.22f, glm::vec3(0.58f, 0.42f, 0.26f))),
	  kitchenPartitionTop(ProceduralShapes::CreateBox(2.8f, 1.45f, 0.22f, glm::vec3(0.58f, 0.42f, 0.26f))),
	  grillBody(ProceduralShapes::CreateBox(2.8f, 1.05f, 1.15f, glm::vec3(0.68f, 0.71f, 0.75f))),
	  grillSurface(ProceduralShapes::CreateBox(2.6f, 0.10f, 0.96f, glm::vec3(0.22f, 0.23f, 0.25f))),
	  grillHood(ProceduralShapes::CreateBox(3.0f, 0.65f, 1.25f, glm::vec3(0.60f, 0.64f, 0.68f))),
	  prepCounter(ProceduralShapes::CreateBox(2.4f, 1.00f, 0.95f, glm::vec3(0.76f, 0.76f, 0.74f))),
	  diningTableTop(ProceduralShapes::CreateCylinder(0.92f, 0.12f, 16, true, glm::vec3(0.66f, 0.45f, 0.24f))),
	  diningTableBarrel(ProceduralShapes::CreateCylinder(0.42f, 0.95f, 14, true, glm::vec3(0.46f, 0.30f, 0.16f))),
	  diningStool(ProceduralShapes::CreateCylinder(0.32f, 0.56f, 14, true, glm::vec3(0.58f, 0.38f, 0.20f))),
	  plazaSlab(ProceduralShapes::CreateBox(14.5f, 0.12f, 6.8f, glm::vec3(0.66f, 0.62f, 0.54f))),
	  plazaStep(ProceduralShapes::CreateBox(3.8f, 0.16f, 1.2f, glm::vec3(0.56f, 0.53f, 0.48f))),
	  signPole(ProceduralShapes::CreateCylinder(0.14f, 5.4f, 14, true, glm::vec3(0.42f, 0.28f, 0.16f))),
	  signClamShell(ProceduralShapes::CreateCylinder(1.25f, 0.24f, 18, true, glm::vec3(0.92f, 0.84f, 0.70f))),
	  signBoard(ProceduralShapes::CreateBox(1.85f, 0.80f, 0.28f, glm::vec3(0.84f, 0.22f, 0.18f))),
	  flagPole(ProceduralShapes::CreateCylinder(0.09f, 5.8f, 12, true, glm::vec3(0.72f, 0.74f, 0.78f))),
	  topBanner(ProceduralShapes::CreateBox(1.45f, 0.85f, 0.06f, glm::vec3(0.92f, 0.24f, 0.20f))),
	  doorsOpen(true),
	  doorAngle(1.25f),
	  flagWaveTime(0.0f)
{
}

void KrustyKrab::ToggleDoors()
{
	doorsOpen = !doorsOpen;
}

bool KrustyKrab::AreDoorsOpen() const
{
	return doorsOpen;
}

void KrustyKrab::Update(float deltaTime)
{
	float targetAngle = doorsOpen ? 1.25f : 0.0f;
	float speed = 3.0f;

	if (doorAngle < targetAngle)
	{
		doorAngle = std::min(targetAngle, doorAngle + speed * deltaTime);
	}
	else if (doorAngle > targetAngle)
	{
		doorAngle = std::max(targetAngle, doorAngle - speed * deltaTime);
	}

	flagWaveTime += deltaTime * 3.0f;
}

void KrustyKrab::Draw(Shader& shader, Camera& camera)
{
	GLint alphaLoc = glGetUniformLocation(shader.ID, "objectAlpha");
	glUniform1f(alphaLoc, 1.0f);

	glm::mat4 root = glm::translate(glm::mat4(1.0f), basePosition);
	root = glm::rotate(root, yawAngle, glm::vec3(0.0f, 1.0f, 0.0f));

	floorSlab.Draw(shader, camera, glm::translate(root, glm::vec3(0.0f, 0.11f, 0.0f)));
	backWall.Draw(shader, camera, glm::translate(root, glm::vec3(0.0f, 2.41f, -4.45f)));
	sideWall.Draw(shader, camera, glm::translate(root, glm::vec3(-5.95f, 2.41f, 0.0f)));
	sideWall.Draw(shader, camera, glm::translate(root, glm::vec3(5.95f, 2.41f, 0.0f)));

	frontPillar.Draw(shader, camera, glm::translate(root, glm::vec3(-5.90f, 2.41f, 4.45f)));
	frontPillar.Draw(shader, camera, glm::translate(root, glm::vec3(5.90f, 2.41f, 4.45f)));
	frontPillar.Draw(shader, camera, glm::translate(root, glm::vec3(-1.62f, 2.41f, 4.45f)));
	frontPillar.Draw(shader, camera, glm::translate(root, glm::vec3(1.62f, 2.41f, 4.45f)));

	frontWainscot.Draw(shader, camera, glm::translate(root, glm::vec3(-3.76f, 0.65f, 4.45f)));
	frontWainscot.Draw(shader, camera, glm::translate(root, glm::vec3(3.76f, 0.65f, 4.45f)));
	frontTopBeam.Draw(shader, camera, glm::translate(root, glm::vec3(0.0f, 4.48f, 4.45f)));

	windowMullion.Draw(shader, camera, glm::translate(root, glm::vec3(-3.76f, 2.65f, 4.45f)));
	windowMullion.Draw(shader, camera, glm::translate(root, glm::vec3(3.76f, 2.65f, 4.45f)));

	const int slatCount = 9;
	const float archRadiusZ = 4.85f;
	const float archRadiusY = 2.45f;
	for (int i = 0; i < slatCount; ++i)
	{
		float t = -1.0f + 2.0f * (static_cast<float>(i) / static_cast<float>(slatCount - 1));
		float theta = t * glm::radians(76.0f);
		float pz = archRadiusZ * std::sin(theta);
		float py = 4.55f + archRadiusY * std::cos(theta);
		float slopeRotX = std::atan2(archRadiusY * std::sin(theta), archRadiusZ * std::cos(theta));

		glm::mat4 slatModel = glm::translate(root, glm::vec3(0.0f, py, pz));
		slatModel = glm::rotate(slatModel, slopeRotX, glm::vec3(1.0f, 0.0f, 0.0f));
		roofSlat.Draw(shader, camera, slatModel);
	}

	roofEndPanel.Draw(shader, camera, glm::translate(root, glm::vec3(-5.95f, 5.45f, 0.0f)));
	roofEndPanel.Draw(shader, camera, glm::translate(root, glm::vec3(5.95f, 5.45f, 0.0f)));
	chimneyPipe.Draw(shader, camera, glm::translate(root, glm::vec3(4.10f, 7.25f, -1.60f)));

	for (int i = 0; i < 6; ++i)
	{
		float fx = -4.25f + static_cast<float>(i) * 1.70f;
		float sway = std::sin(flagWaveTime + static_cast<float>(i) * 0.8f) * 0.12f;
		glm::mat4 fModel = glm::translate(root, glm::vec3(fx, 4.15f, 4.78f));
		fModel = glm::rotate(fModel, sway, glm::vec3(1.0f, 0.0f, 0.0f));
		int colorIdx = i % 4;
		if (colorIdx == 0) flagRed.Draw(shader, camera, fModel);
		else if (colorIdx == 1) flagYellow.Draw(shader, camera, fModel);
		else if (colorIdx == 2) flagBlue.Draw(shader, camera, fModel);
		else flagWhite.Draw(shader, camera, fModel);
	}

	glm::mat4 leftDoorPivot = glm::translate(root, glm::vec3(-1.45f, 1.70f, 4.45f));
	leftDoorPivot = glm::rotate(leftDoorPivot, -doorAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 leftDoorModel = glm::translate(leftDoorPivot, glm::vec3(0.71f, 0.0f, 0.0f));
	doorPanel.Draw(shader, camera, leftDoorModel);
	doorHandle.Draw(shader, camera, glm::translate(leftDoorModel, glm::vec3(0.50f, -0.05f, 0.12f)));

	glm::mat4 rightDoorPivot = glm::translate(root, glm::vec3(1.45f, 1.70f, 4.45f));
	rightDoorPivot = glm::rotate(rightDoorPivot, doorAngle, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 rightDoorModel = glm::translate(rightDoorPivot, glm::vec3(-0.71f, 0.0f, 0.0f));
	doorPanel.Draw(shader, camera, rightDoorModel);
	doorHandle.Draw(shader, camera, glm::translate(rightDoorModel, glm::vec3(-0.50f, -0.05f, 0.12f)));

	glm::mat4 boatRoot = glm::translate(root, glm::vec3(-2.55f, 0.22f, -0.35f));
	boatCounterBody.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.0f, 0.575f, 0.0f)));
	counterTop.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.0f, 1.21f, 0.0f)));
	glm::mat4 bowModel = glm::translate(boatRoot, glm::vec3(0.0f, 0.58f, 2.25f));
	bowModel = glm::rotate(bowModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	boatCounterBow.Draw(shader, camera, bowModel);
	cashRegisterBase.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.15f, 1.44f, 0.25f)));
	cashRegisterScreen.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.15f, 1.72f, 0.15f)));

	kitchenPartitionLeft.Draw(shader, camera, glm::translate(root, glm::vec3(-3.65f, 2.32f, -2.05f)));
	kitchenPartitionRight.Draw(shader, camera, glm::translate(root, glm::vec3(4.55f, 2.32f, -2.05f)));
	kitchenPartitionBottom.Draw(shader, camera, glm::translate(root, glm::vec3(-0.10f, 0.85f, -2.05f)));
	kitchenPartitionTop.Draw(shader, camera, glm::translate(root, glm::vec3(-0.10f, 3.70f, -2.05f)));

	grillBody.Draw(shader, camera, glm::translate(root, glm::vec3(-1.40f, 0.74f, -3.45f)));
	grillSurface.Draw(shader, camera, glm::translate(root, glm::vec3(-1.40f, 1.32f, -3.45f)));
	grillHood.Draw(shader, camera, glm::translate(root, glm::vec3(-1.40f, 3.35f, -3.45f)));
	prepCounter.Draw(shader, camera, glm::translate(root, glm::vec3(2.40f, 0.72f, -3.55f)));

	const float tableCoords[3][2] = {
		{  3.10f,  1.85f },
		{  3.10f, -0.45f },
		{ -3.75f,  2.35f }
	};

	for (int i = 0; i < 3; ++i)
	{
		float tx = tableCoords[i][0];
		float tz = tableCoords[i][1];
		diningTableBarrel.Draw(shader, camera, glm::translate(root, glm::vec3(tx, 0.70f, tz)));
		diningTableTop.Draw(shader, camera, glm::translate(root, glm::vec3(tx, 1.24f, tz)));

		diningStool.Draw(shader, camera, glm::translate(root, glm::vec3(tx - 1.15f, 0.50f, tz)));
		diningStool.Draw(shader, camera, glm::translate(root, glm::vec3(tx + 1.15f, 0.50f, tz)));
		diningStool.Draw(shader, camera, glm::translate(root, glm::vec3(tx, 0.50f, tz + 1.15f)));
	}

	plazaSlab.Draw(shader, camera, glm::translate(root, glm::vec3(0.0f, 0.06f, 8.05f)));
	plazaStep.Draw(shader, camera, glm::translate(root, glm::vec3(0.0f, 0.14f, 5.15f)));

	signPole.Draw(shader, camera, glm::translate(root, glm::vec3(-5.8f, 2.75f, 9.6f)));
	glm::mat4 clamModel = glm::translate(root, glm::vec3(-5.8f, 5.65f, 9.6f));
	clamModel = glm::rotate(clamModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	signClamShell.Draw(shader, camera, clamModel);
	signBoard.Draw(shader, camera, glm::translate(root, glm::vec3(-5.8f, 5.65f, 9.75f)));

	flagPole.Draw(shader, camera, glm::translate(root, glm::vec3(5.8f, 2.95f, 9.6f)));
	glm::mat4 bannerModel = glm::translate(root, glm::vec3(6.55f, 5.35f, 9.6f));
	bannerModel = glm::rotate(bannerModel, std::sin(flagWaveTime) * 0.14f, glm::vec3(0.0f, 1.0f, 0.0f));
	topBanner.Draw(shader, camera, bannerModel);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	glUniform1f(alphaLoc, 0.36f);

	glassWindow.Draw(shader, camera, glm::translate(root, glm::vec3(-3.76f, 2.65f, 4.45f)));
	glassWindow.Draw(shader, camera, glm::translate(root, glm::vec3(3.76f, 2.65f, 4.45f)));
	doorGlass.Draw(shader, camera, glm::translate(leftDoorModel, glm::vec3(0.0f, 0.35f, 0.0f)));
	doorGlass.Draw(shader, camera, glm::translate(rightDoorModel, glm::vec3(0.0f, 0.35f, 0.0f)));

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glUniform1f(alphaLoc, 1.0f);
}