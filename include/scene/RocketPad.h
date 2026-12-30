#ifndef ROCKET_PAD_H
#define ROCKET_PAD_H

#include <glm/glm.hpp>
#include "Mesh.h"
#include "shaderClass.h"
#include "Camera.h"

class RocketPad
{
public:
	RocketPad(float x = -18.0f, float z = -15.0f);

	void Update(float deltaTime);
	void Draw(Shader& shader, Camera& camera);

	void TriggerLaunch();
	void Reset();
	void ToggleLaunchOrReset();
	void SetAutoLoop(bool enabled);
	bool IsLaunching() const;

private:
	glm::vec3 basePosition;

	Mesh baseSlab;
	Mesh launchDeck;
	Mesh pillarMesh;
	Mesh beaconMesh;
	Mesh gantryTower;
	Mesh gantryArm;

	Mesh rocketBody;
	Mesh rocketStripe;
	Mesh rocketWindow;
	Mesh rocketNose;
	Mesh rocketNozzle;
	Mesh rocketFin;
	Mesh flameCone;

	bool launching;
	bool autoLoop;
	float flightTime;
	float waitTimer;
	float climbSpeed;
	float maxAltitude;
	float waveAmplitude;
	float waveFrequency;
};

#endif