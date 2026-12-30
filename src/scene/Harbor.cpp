#include "scene/Harbor.h"
#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

Harbor::Harbor(float centerX, float centerZ)
	: basePosition(centerX, Terrain::getHeightAt(centerX, centerZ), centerZ),
	  animTime(0.0f),
	  mainPierDeck(ProceduralShapes::CreateBox(10.4f, 0.28f, 3.4f, glm::vec3(0.54f, 0.37f, 0.22f))),
	  crossPierDeck(ProceduralShapes::CreateBox(3.4f, 0.28f, 11.2f, glm::vec3(0.52f, 0.35f, 0.20f))),
	  deckPlankTrim(ProceduralShapes::CreateBox(10.4f, 0.14f, 0.18f, glm::vec3(0.42f, 0.27f, 0.15f))),
	  pilingPost(ProceduralShapes::CreateCylinder(0.24f, 5.2f, 14, true, glm::vec3(0.38f, 0.25f, 0.14f))),
	  bollardCap(ProceduralShapes::CreateCylinder(0.28f, 0.14f, 14, true, glm::vec3(0.26f, 0.28f, 0.32f))),
	  crateBox(ProceduralShapes::CreateBox(1.10f, 1.05f, 1.10f, glm::vec3(0.66f, 0.46f, 0.24f))),
	  crateBand(ProceduralShapes::CreateBox(1.14f, 0.16f, 1.14f, glm::vec3(0.44f, 0.28f, 0.14f))),
	  boothBody(ProceduralShapes::CreateCylinder(1.05f, 1.95f, 16, true, glm::vec3(0.58f, 0.40f, 0.22f))),
	  boothRoof(ProceduralShapes::CreateCone(1.38f, 0.95f, 16, true, glm::vec3(0.20f, 0.56f, 0.80f))),
	  boothCounter(ProceduralShapes::CreateBox(1.50f, 0.14f, 0.55f, glm::vec3(0.72f, 0.54f, 0.32f))),
	  cranePost(ProceduralShapes::CreateBox(0.26f, 3.4f, 0.26f, glm::vec3(0.34f, 0.38f, 0.42f))),
	  craneArm(ProceduralShapes::CreateBox(2.6f, 0.22f, 0.22f, glm::vec3(0.34f, 0.38f, 0.42f))),
	  craneCable(ProceduralShapes::CreateCylinder(0.04f, 1.8f, 8, true, glm::vec3(0.22f, 0.24f, 0.26f))),
	  craneHook(ProceduralShapes::CreateSphere(0.18f, 10, 8, false, true, glm::vec3(0.86f, 0.68f, 0.16f))),
	  buoyBaseRed(ProceduralShapes::CreateSphere(0.52f, 14, 10, false, true, glm::vec3(0.86f, 0.22f, 0.20f))),
	  buoyBaseYellow(ProceduralShapes::CreateSphere(0.52f, 14, 10, false, true, glm::vec3(0.95f, 0.78f, 0.18f))),
	  buoyTop(ProceduralShapes::CreateCylinder(0.20f, 0.10f, 0.75f, 12, true, glm::vec3(0.92f, 0.92f, 0.90f))),
	  buoyLight(ProceduralShapes::CreateSphere(0.14f, 10, 8, false, true, glm::vec3(1.0f, 0.92f, 0.35f))),
	  subHullYellow(ProceduralShapes::CreateCylinder(0.95f, 0.95f, 3.1f, 20, true, glm::vec3(0.96f, 0.78f, 0.14f))),
	  subCapYellow(ProceduralShapes::CreateSphere(0.95f, 20, 14, false, true, glm::vec3(0.96f, 0.78f, 0.14f))),
	  subTowerYellow(ProceduralShapes::CreateCylinder(0.55f, 0.48f, 0.65f, 16, true, glm::vec3(0.90f, 0.70f, 0.12f))),
	  subFinYellow(ProceduralShapes::CreateBox(1.95f, 0.12f, 0.65f, glm::vec3(0.84f, 0.24f, 0.18f))),
	  subStripeRed(ProceduralShapes::CreateCylinder(0.98f, 0.98f, 0.32f, 20, true, glm::vec3(0.84f, 0.22f, 0.18f))),
	  subPorthole(ProceduralShapes::CreateCylinder(0.22f, 0.12f, 14, true, glm::vec3(0.28f, 0.78f, 0.95f))),
	  subPropellerHub(ProceduralShapes::CreateCylinder(0.22f, 0.36f, 12, true, glm::vec3(0.32f, 0.35f, 0.40f))),
	  subPropellerBlade(ProceduralShapes::CreateBox(1.10f, 0.18f, 0.08f, glm::vec3(0.76f, 0.78f, 0.82f))),
	  subGlassDome(ProceduralShapes::CreateSphere(0.68f, 18, 12, true, true, glm::vec3(0.45f, 0.86f, 0.98f))),
	  boatHullTeal(ProceduralShapes::CreateBox(1.65f, 0.78f, 3.0f, glm::vec3(0.16f, 0.68f, 0.72f))),
	  boatBowTeal(ProceduralShapes::CreateCone(0.88f, 1.45f, 12, true, glm::vec3(0.16f, 0.68f, 0.72f))),
	  boatTrimOrange(ProceduralShapes::CreateBox(1.72f, 0.18f, 3.05f, glm::vec3(0.94f, 0.46f, 0.18f))),
	  boatFinOrange(ProceduralShapes::CreateBox(0.14f, 0.85f, 0.75f, glm::vec3(0.94f, 0.46f, 0.18f))),
	  boatSeat(ProceduralShapes::CreateBox(1.15f, 0.42f, 0.65f, glm::vec3(0.82f, 0.28f, 0.22f))),
	  boatGlassCanopy(ProceduralShapes::CreateSphere(0.82f, 18, 12, true, true, glm::vec3(0.55f, 0.90f, 0.98f)))
{
	auto makeBuoyPos = [centerX, centerZ](float dx, float dz)
	{
		float wx = centerX + dx;
		float wz = centerZ + dz;
		float wy = std::max(Terrain::getHeightAt(centerX, centerZ), Terrain::getHeightAt(wx, wz)) + 2.2f;
		return glm::vec3(wx, wy, wz);
	};

	buoys = {
		{ makeBuoyPos( 7.5f,  7.2f), 0.0f, true  },
		{ makeBuoyPos( 7.5f, -7.2f), 1.6f, false },
		{ makeBuoyPos(18.0f,  5.5f), 3.1f, false },
		{ makeBuoyPos(18.0f, -5.5f), 4.7f, true  }
	};
}

void Harbor::Update(float deltaTime)
{
	animTime += deltaTime;
}

void Harbor::Draw(Shader& shader, Camera& camera)
{
	GLint alphaLoc = glGetUniformLocation(shader.ID, "objectAlpha");
	glUniform1f(alphaLoc, 1.0f);

	glm::mat4 root = glm::translate(glm::mat4(1.0f), basePosition);
	const float deckY = 1.65f;

	mainPierDeck.Draw(shader, camera, glm::translate(root, glm::vec3(-2.0f, deckY, 0.0f)));
	crossPierDeck.Draw(shader, camera, glm::translate(root, glm::vec3(3.2f, deckY, 0.0f)));

	deckPlankTrim.Draw(shader, camera, glm::translate(root, glm::vec3(-2.0f, deckY + 0.16f,  1.62f)));
	deckPlankTrim.Draw(shader, camera, glm::translate(root, glm::vec3(-2.0f, deckY + 0.16f, -1.62f)));

	const float pilingCoords[12][2] = {
		{ -6.8f, -1.45f },
		{ -6.8f,  1.45f },
		{ -3.2f, -1.45f },
		{ -3.2f,  1.45f },
		{  0.4f, -1.45f },
		{  0.4f,  1.45f },
		{  1.8f, -5.20f },
		{  4.6f, -5.20f },
		{  1.8f, -1.80f },
		{  4.6f, -1.80f },
		{  1.8f,  5.20f },
		{  4.6f,  5.20f }
	};

	for (int i = 0; i < 12; ++i)
	{
		float px = pilingCoords[i][0];
		float pz = pilingCoords[i][1];
		pilingPost.Draw(shader, camera, glm::translate(root, glm::vec3(px, deckY - 1.85f, pz)));
		bollardCap.Draw(shader, camera, glm::translate(root, glm::vec3(px, deckY + 0.80f, pz)));
	}

	crateBox.Draw(shader, camera, glm::translate(root, glm::vec3(2.8f, deckY + 0.66f, -3.5f)));
	crateBand.Draw(shader, camera, glm::translate(root, glm::vec3(2.8f, deckY + 0.66f, -3.5f)));
	crateBox.Draw(shader, camera, glm::translate(root, glm::vec3(3.9f, deckY + 0.66f, -2.8f)));
	crateBand.Draw(shader, camera, glm::translate(root, glm::vec3(3.9f, deckY + 0.66f, -2.8f)));
	glm::mat4 topCrate = glm::translate(root, glm::vec3(3.2f, deckY + 1.71f, -3.2f));
	topCrate = glm::rotate(topCrate, glm::radians(22.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	crateBox.Draw(shader, camera, topCrate);
	crateBand.Draw(shader, camera, topCrate);

	glm::mat4 boothRoot = glm::translate(root, glm::vec3(-4.8f, deckY + 0.14f, -0.35f));
	boothBody.Draw(shader, camera, glm::translate(boothRoot, glm::vec3(0.0f, 0.975f, 0.0f)));
	boothRoof.Draw(shader, camera, glm::translate(boothRoot, glm::vec3(0.0f, 2.42f, 0.0f)));
	boothCounter.Draw(shader, camera, glm::translate(boothRoot, glm::vec3(0.0f, 1.05f, 0.95f)));

	glm::mat4 craneRoot = glm::translate(root, glm::vec3(3.5f, deckY + 0.14f, 3.6f));
	cranePost.Draw(shader, camera, glm::translate(craneRoot, glm::vec3(0.0f, 1.70f, 0.0f)));
	craneArm.Draw(shader, camera, glm::translate(craneRoot, glm::vec3(1.15f, 3.25f, 0.0f)));
	float hookSway = std::sin(animTime * 1.8f) * 0.08f;
	glm::mat4 cablePivot = glm::translate(craneRoot, glm::vec3(2.25f, 3.15f, 0.0f));
	cablePivot = glm::rotate(cablePivot, hookSway, glm::vec3(0.0f, 0.0f, 1.0f));
	craneCable.Draw(shader, camera, glm::translate(cablePivot, glm::vec3(0.0f, -0.90f, 0.0f)));
	craneHook.Draw(shader, camera, glm::translate(cablePivot, glm::vec3(0.0f, -1.85f, 0.0f)));

	for (const auto& buoy : buoys)
	{
		float bob = std::sin(animTime * 2.1f + buoy.phase) * 0.28f;
		float tilt = std::cos(animTime * 1.5f + buoy.phase) * 0.12f;
		glm::mat4 bModel = glm::translate(glm::mat4(1.0f), buoy.anchorPos + glm::vec3(0.0f, bob, 0.0f));
		bModel = glm::rotate(bModel, tilt, glm::vec3(0.0f, 0.0f, 1.0f));
		if (buoy.isRed)
		{
			buoyBaseRed.Draw(shader, camera, bModel);
		}
		else
		{
			buoyBaseYellow.Draw(shader, camera, bModel);
		}
		buoyTop.Draw(shader, camera, glm::translate(bModel, glm::vec3(0.0f, 0.68f, 0.0f)));
		buoyLight.Draw(shader, camera, glm::translate(bModel, glm::vec3(0.0f, 1.12f, 0.0f)));
	}

	float subAngle = animTime * 0.42f;
	float subRx = 6.2f;
	float subRz = 9.5f;
	float subCenterX = basePosition.x + 13.5f;
	float subCenterZ = basePosition.z;
	float subX = subCenterX + subRx * std::cos(subAngle);
	float subZ = subCenterZ + subRz * std::sin(subAngle);
	float subVx = -subRx * std::sin(subAngle);
	float subVz =  subRz * std::cos(subAngle);
	float subYaw = std::atan2(subVx, subVz);
	float subGround = std::max(basePosition.y, Terrain::getHeightAt(subX, subZ));
	float subY = subGround + 3.6f + std::sin(animTime * 1.7f) * 0.45f;
	float subPitch = -std::cos(animTime * 1.7f) * 0.08f;

	glm::mat4 subRoot = glm::translate(glm::mat4(1.0f), glm::vec3(subX, subY, subZ));
	subRoot = glm::rotate(subRoot, subYaw, glm::vec3(0.0f, 1.0f, 0.0f));
	subRoot = glm::rotate(subRoot, subPitch, glm::vec3(1.0f, 0.0f, 0.0f));

	glm::mat4 subHullModel = glm::rotate(subRoot, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	subHullYellow.Draw(shader, camera, subHullModel);
	subCapYellow.Draw(shader, camera, glm::translate(subRoot, glm::vec3(0.0f, 0.0f,  1.55f)));
	subCapYellow.Draw(shader, camera, glm::translate(subRoot, glm::vec3(0.0f, 0.0f, -1.55f)));
	subStripeRed.Draw(shader, camera, glm::rotate(glm::translate(subRoot, glm::vec3(0.0f, 0.0f, 0.55f)), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
	subTowerYellow.Draw(shader, camera, glm::translate(subRoot, glm::vec3(0.0f, 0.98f, 0.10f)));
	subFinYellow.Draw(shader, camera, glm::translate(subRoot, glm::vec3(0.0f, -0.05f, -0.35f)));

	glm::mat4 tailFin = glm::translate(subRoot, glm::vec3(0.0f, 0.35f, -1.95f));
	tailFin = glm::rotate(tailFin, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	tailFin = glm::scale(tailFin, glm::vec3(0.65f, 1.0f, 1.0f));
	subFinYellow.Draw(shader, camera, tailFin);

	for (int i = -1; i <= 1; i += 2)
	{
		glm::mat4 portLeft = glm::translate(subRoot, glm::vec3(-0.92f, 0.10f, static_cast<float>(i) * 0.65f));
		portLeft = glm::rotate(portLeft, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		subPorthole.Draw(shader, camera, portLeft);

		glm::mat4 portRight = glm::translate(subRoot, glm::vec3(0.92f, 0.10f, static_cast<float>(i) * 0.65f));
		portRight = glm::rotate(portRight, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		subPorthole.Draw(shader, camera, portRight);
	}

	glm::mat4 subPropRoot = glm::translate(subRoot, glm::vec3(0.0f, 0.0f, -2.58f));
	subPropellerHub.Draw(shader, camera, glm::rotate(subPropRoot, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
	glm::mat4 subPropSpin = glm::rotate(subPropRoot, animTime * 9.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	subPropellerBlade.Draw(shader, camera, subPropSpin);
	subPropellerBlade.Draw(shader, camera, glm::rotate(subPropSpin, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f)));

	float boatAngle = -animTime * 0.50f + 1.1f;
	float boatRx = 9.5f;
	float boatRz = 4.2f;
	float boatCenterX = basePosition.x + 1.5f;
	float boatCenterZ = basePosition.z - 11.8f;
	float boatX = boatCenterX + boatRx * std::cos(boatAngle);
	float boatZ = boatCenterZ + boatRz * std::sin(boatAngle);
	float boatVx =  boatRx * std::sin(boatAngle);
	float boatVz = -boatRz * std::cos(boatAngle);
	float boatYaw = std::atan2(boatVx, boatVz);
	float boatGround = std::max(basePosition.y, Terrain::getHeightAt(boatX, boatZ));
	float boatY = boatGround + 3.0f + std::sin(animTime * 2.2f + 1.5f) * 0.35f;
	float boatRoll = std::sin(animTime * 2.0f) * 0.07f;

	glm::mat4 boatRoot = glm::translate(glm::mat4(1.0f), glm::vec3(boatX, boatY, boatZ));
	boatRoot = glm::rotate(boatRoot, boatYaw, glm::vec3(0.0f, 1.0f, 0.0f));
	boatRoot = glm::rotate(boatRoot, boatRoll, glm::vec3(0.0f, 0.0f, 1.0f));

	boatHullTeal.Draw(shader, camera, boatRoot);
	boatTrimOrange.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.0f, 0.32f, 0.0f)));
	glm::mat4 bowModel = glm::translate(boatRoot, glm::vec3(0.0f, 0.0f, 2.22f));
	bowModel = glm::rotate(bowModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	boatBowTeal.Draw(shader, camera, bowModel);
	boatSeat.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(0.0f, 0.56f, -0.35f)));
	boatFinOrange.Draw(shader, camera, glm::translate(boatRoot, glm::vec3(-0.72f, 0.58f, -1.25f)));
	boatFinOrange.Draw(shader, camera, glm::translate(boatRoot, glm::vec3( 0.72f, 0.58f, -1.25f)));

	glm::mat4 boatPropRoot = glm::translate(boatRoot, glm::vec3(0.0f, -0.05f, -1.68f));
	subPropellerHub.Draw(shader, camera, glm::rotate(boatPropRoot, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
	glm::mat4 boatPropSpin = glm::rotate(boatPropRoot, -animTime * 10.5f, glm::vec3(0.0f, 0.0f, 1.0f));
	subPropellerBlade.Draw(shader, camera, glm::scale(boatPropSpin, glm::vec3(0.75f, 0.75f, 1.0f)));
	subPropellerBlade.Draw(shader, camera, glm::scale(glm::rotate(boatPropSpin, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f)), glm::vec3(0.75f, 0.75f, 1.0f)));

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	glUniform1f(alphaLoc, 0.42f);

	subGlassDome.Draw(shader, camera, glm::translate(subRoot, glm::vec3(0.0f, 1.25f, 0.10f)));
	boatGlassCanopy.Draw(shader, camera, glm::scale(glm::translate(boatRoot, glm::vec3(0.0f, 0.36f, 0.10f)), glm::vec3(0.95f, 0.85f, 1.35f)));

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glUniform1f(alphaLoc, 1.0f);
}