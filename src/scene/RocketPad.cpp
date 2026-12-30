#include "scene/RocketPad.h"
#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

RocketPad::RocketPad(float x, float z)
	: basePosition(x, Terrain::getHeightAt(x, z), z),
	  baseSlab(ProceduralShapes::CreateBox(7.2f, 0.6f, 7.2f, glm::vec3(0.45f, 0.47f, 0.50f))),
	  launchDeck(ProceduralShapes::CreateCylinder(2.6f, 0.35f, 24, true, glm::vec3(0.30f, 0.32f, 0.36f))),
	  pillarMesh(ProceduralShapes::CreateBox(0.55f, 2.2f, 0.55f, glm::vec3(0.38f, 0.40f, 0.44f))),
	  beaconMesh(ProceduralShapes::CreateSphere(0.28f, 16, 12, false, true, glm::vec3(1.0f, 0.55f, 0.10f))),
	  gantryTower(ProceduralShapes::CreateBox(0.5f, 7.6f, 0.5f, glm::vec3(0.75f, 0.25f, 0.20f))),
	  gantryArm(ProceduralShapes::CreateBox(1.8f, 0.25f, 0.3f, glm::vec3(0.60f, 0.62f, 0.65f))),
	  rocketBody(ProceduralShapes::CreateCylinder(0.85f, 0.85f, 4.4f, 24, true, glm::vec3(0.92f, 0.94f, 0.96f))),
	  rocketStripe(ProceduralShapes::CreateCylinder(0.88f, 0.88f, 0.55f, 24, true, glm::vec3(0.85f, 0.18f, 0.18f))),
	  rocketWindow(ProceduralShapes::CreateCylinder(0.30f, 0.14f, 16, true, glm::vec3(0.20f, 0.72f, 0.95f))),
	  rocketNose(ProceduralShapes::CreateCone(0.85f, 1.9f, 24, true, glm::vec3(0.85f, 0.18f, 0.18f))),
	  rocketNozzle(ProceduralShapes::CreateCylinder(0.62f, 0.40f, 0.7f, 18, true, glm::vec3(0.22f, 0.24f, 0.28f))),
	  rocketFin(ProceduralShapes::CreateBox(0.12f, 1.35f, 0.85f, glm::vec3(0.85f, 0.18f, 0.18f))),
	  flameCone(ProceduralShapes::CreateCone(0.55f, 1.8f, 16, true, glm::vec3(1.0f, 0.60f, 0.08f))),
	  launching(true),
	  autoLoop(true),
	  flightTime(0.0f),
	  waitTimer(0.0f),
	  climbSpeed(8.5f),
	  maxAltitude(52.0f),
	  waveAmplitude(4.5f),
	  waveFrequency(0.32f)
{
}

void RocketPad::TriggerLaunch()
{
	launching = true;
	waitTimer = 0.0f;
}

void RocketPad::Reset()
{
	launching = false;
	flightTime = 0.0f;
	waitTimer = 0.0f;
}

void RocketPad::ToggleLaunchOrReset()
{
	if (launching || flightTime > 0.0f)
	{
		Reset();
	}
	else
	{
		TriggerLaunch();
	}
}

void RocketPad::SetAutoLoop(bool enabled)
{
	autoLoop = enabled;
}

bool RocketPad::IsLaunching() const
{
	return launching;
}

void RocketPad::Update(float deltaTime)
{
	if (launching)
	{
		flightTime += deltaTime;
		float altitude = climbSpeed * flightTime;
		if (altitude >= maxAltitude)
		{
			flightTime = 0.0f;
			launching = false;
			waitTimer = 0.0f;
		}
	}
	else if (autoLoop)
	{
		waitTimer += deltaTime;
		if (waitTimer >= 2.0f)
		{
			waitTimer = 0.0f;
			launching = true;
		}
	}
}

void RocketPad::Draw(Shader& shader, Camera& camera)
{
	glm::mat4 padRoot = glm::translate(glm::mat4(1.0f), basePosition);

	baseSlab.Draw(shader, camera, glm::translate(padRoot, glm::vec3(0.0f, 0.3f, 0.0f)));
	launchDeck.Draw(shader, camera, glm::translate(padRoot, glm::vec3(0.0f, 0.775f, 0.0f)));

	const float cornerOffsets[4][2] = {
		{ -2.9f, -2.9f },
		{  2.9f, -2.9f },
		{ -2.9f,  2.9f },
		{  2.9f,  2.9f }
	};

	for (int i = 0; i < 4; ++i)
	{
		float cx = cornerOffsets[i][0];
		float cz = cornerOffsets[i][1];
		pillarMesh.Draw(shader, camera, glm::translate(padRoot, glm::vec3(cx, 1.7f, cz)));
		beaconMesh.Draw(shader, camera, glm::translate(padRoot, glm::vec3(cx, 2.95f, cz)));
	}

	gantryTower.Draw(shader, camera, glm::translate(padRoot, glm::vec3(-2.45f, 4.4f, 0.0f)));
	gantryArm.Draw(shader, camera, glm::translate(padRoot, glm::vec3(-1.45f, 4.8f, 0.0f)));
	gantryArm.Draw(shader, camera, glm::translate(padRoot, glm::vec3(-1.45f, 6.8f, 0.0f)));

	float altitude = climbSpeed * flightTime;
	float waveX = 0.0f;
	float tiltZ = 0.0f;

	if (flightTime > 0.0f)
	{
		waveX = waveAmplitude * std::sin(altitude * waveFrequency);
		float slope = waveAmplitude * waveFrequency * std::cos(altitude * waveFrequency);
		tiltZ = -std::atan(slope) * 0.55f;
	}

	glm::mat4 rocketRoot = glm::translate(padRoot, glm::vec3(waveX, 1.25f + altitude, 0.0f));
	rocketRoot = glm::rotate(rocketRoot, tiltZ, glm::vec3(0.0f, 0.0f, 1.0f));

	rocketNozzle.Draw(shader, camera, glm::translate(rocketRoot, glm::vec3(0.0f, 0.35f, 0.0f)));
	rocketBody.Draw(shader, camera, glm::translate(rocketRoot, glm::vec3(0.0f, 2.9f, 0.0f)));
	rocketStripe.Draw(shader, camera, glm::translate(rocketRoot, glm::vec3(0.0f, 4.45f, 0.0f)));
	rocketNose.Draw(shader, camera, glm::translate(rocketRoot, glm::vec3(0.0f, 6.05f, 0.0f)));

	glm::mat4 windowModel = glm::translate(rocketRoot, glm::vec3(0.0f, 3.25f, 0.83f));
	windowModel = glm::rotate(windowModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	rocketWindow.Draw(shader, camera, windowModel);

	for (int i = 0; i < 4; ++i)
	{
		float angle = glm::radians(90.0f * static_cast<float>(i));
		glm::mat4 finModel = glm::rotate(rocketRoot, angle, glm::vec3(0.0f, 1.0f, 0.0f));
		finModel = glm::translate(finModel, glm::vec3(0.0f, 1.2f, 1.02f));
		rocketFin.Draw(shader, camera, finModel);
	}

	if (launching)
	{
		float flameScale = 0.85f + 0.25f * std::sin(flightTime * 28.0f);
		glm::mat4 flameModel = glm::translate(rocketRoot, glm::vec3(0.0f, -0.85f * flameScale, 0.0f));
		flameModel = glm::rotate(flameModel, glm::radians(180.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		flameModel = glm::scale(flameModel, glm::vec3(1.0f, flameScale, 1.0f));
		flameCone.Draw(shader, camera, flameModel);
	}
}