#ifndef JELLYFISH_FIELDS_H
#define JELLYFISH_FIELDS_H

#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "shaderClass.h"
#include "Camera.h"

class JellyfishFields
{
public:
	JellyfishFields(float centerX = -25.0f, float centerZ = 18.0f);

	void Update(float deltaTime);
	void Draw(Shader& shader, Camera& camera);

private:
	struct JellyfishInstance
	{
		glm::vec3 anchorPos;
		float phase;
		float speed;
		float driftRadius;
		float scale;
		bool isPurple;
	};

	struct KelpInstance
	{
		glm::vec3 pos;
		float heightScale;
		float phase;
		float yaw;
	};

	struct TubeClusterInstance
	{
		glm::vec3 pos;
		float scale;
		float yaw;
		int colorType;
	};

	struct BrainCoralInstance
	{
		glm::vec3 pos;
		float scale;
		int colorType;
	};

	struct CoralArchInstance
	{
		glm::vec3 pos;
		float yaw;
		float scale;
		bool isPurple;
	};

	glm::vec3 centerPosition;
	float animTime;

	Mesh jellyBellPink;
	Mesh jellyBellPurple;
	Mesh jellySpot;
	Mesh jellyTentaclePink;
	Mesh jellyTentaclePurple;

	Mesh archSegmentCoral;
	Mesh archSegmentPurple;

	Mesh brainCoralOrange;
	Mesh brainCoralTeal;
	Mesh brainCoralMagenta;

	Mesh tubeCoralYellow;
	Mesh tubeCoralPink;
	Mesh tubeCoralBlue;

	Mesh kelpSegment;
	Mesh kelpLeaf;

	Mesh signPost;
	Mesh signBoard;
	Mesh signTrim;

	std::vector<JellyfishInstance> jellyfishList;
	std::vector<KelpInstance> kelpList;
	std::vector<TubeClusterInstance> tubeClusters;
	std::vector<BrainCoralInstance> brainCorals;
	std::vector<CoralArchInstance> coralArches;
};

#endif