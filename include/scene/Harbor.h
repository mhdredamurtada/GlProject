#ifndef HARBOR_H
#define HARBOR_H

#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "shaderClass.h"
#include "Camera.h"

class Harbor
{
public:
	Harbor(float centerX = 22.0f, float centerZ = -22.0f);

	void Update(float deltaTime);
	void Draw(Shader& shader, Camera& camera);

private:
	struct BuoyInstance
	{
		glm::vec3 anchorPos;
		float phase;
		bool isRed;
	};

	glm::vec3 basePosition;
	float animTime;

	Mesh mainPierDeck;
	Mesh crossPierDeck;
	Mesh deckPlankTrim;
	Mesh pilingPost;
	Mesh bollardCap;
	Mesh crateBox;
	Mesh crateBand;
	Mesh boothBody;
	Mesh boothRoof;
	Mesh boothCounter;
	Mesh cranePost;
	Mesh craneArm;
	Mesh craneCable;
	Mesh craneHook;

	Mesh buoyBaseRed;
	Mesh buoyBaseYellow;
	Mesh buoyTop;
	Mesh buoyLight;

	Mesh subHullYellow;
	Mesh subCapYellow;
	Mesh subTowerYellow;
	Mesh subFinYellow;
	Mesh subStripeRed;
	Mesh subPorthole;
	Mesh subPropellerHub;
	Mesh subPropellerBlade;
	Mesh subGlassDome;

	Mesh boatHullTeal;
	Mesh boatBowTeal;
	Mesh boatTrimOrange;
	Mesh boatFinOrange;
	Mesh boatSeat;
	Mesh boatGlassCanopy;

	std::vector<BuoyInstance> buoys;
};

#endif