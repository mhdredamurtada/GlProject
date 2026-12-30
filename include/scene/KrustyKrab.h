#ifndef KRUSTY_KRAB_H
#define KRUSTY_KRAB_H

#include <glm/glm.hpp>
#include "Mesh.h"
#include "shaderClass.h"
#include "Camera.h"

class KrustyKrab
{
public:
	KrustyKrab(float x = 14.0f, float z = 8.0f, float yawDegrees = -20.0f);

	void Update(float deltaTime);
	void Draw(Shader& shader, Camera& camera);

	void ToggleDoors();
	bool AreDoorsOpen() const;

private:
	glm::vec3 basePosition;
	float yawAngle;

	Mesh floorSlab;
	Mesh backWall;
	Mesh sideWall;
	Mesh frontPillar;
	Mesh frontWainscot;
	Mesh frontTopBeam;
	Mesh windowMullion;
	Mesh roofSlat;
	Mesh roofEndPanel;
	Mesh chimneyPipe;

	Mesh flagRed;
	Mesh flagYellow;
	Mesh flagBlue;
	Mesh flagWhite;

	Mesh doorPanel;
	Mesh doorHandle;
	Mesh glassWindow;
	Mesh doorGlass;

	Mesh boatCounterBody;
	Mesh boatCounterBow;
	Mesh counterTop;
	Mesh cashRegisterBase;
	Mesh cashRegisterScreen;

	Mesh kitchenPartitionLeft;
	Mesh kitchenPartitionRight;
	Mesh kitchenPartitionBottom;
	Mesh kitchenPartitionTop;
	Mesh grillBody;
	Mesh grillSurface;
	Mesh grillHood;
	Mesh prepCounter;

	Mesh diningTableTop;
	Mesh diningTableBarrel;
	Mesh diningStool;

	Mesh plazaSlab;
	Mesh plazaStep;
	Mesh signPole;
	Mesh signClamShell;
	Mesh signBoard;
	Mesh flagPole;
	Mesh topBanner;

	bool doorsOpen;
	float doorAngle;
	float flagWaveTime;
};

#endif