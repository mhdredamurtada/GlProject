#include "scene/JellyfishFields.h"
#include "scene/Terrain.h"
#include "ProceduralShapes.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

JellyfishFields::JellyfishFields(float centerX, float centerZ)
	: centerPosition(centerX, Terrain::getHeightAt(centerX, centerZ), centerZ),
	  animTime(0.0f),
	  jellyBellPink(ProceduralShapes::CreateSphere(0.75f, 18, 12, true, true, glm::vec3(0.98f, 0.42f, 0.72f))),
	  jellyBellPurple(ProceduralShapes::CreateSphere(0.75f, 18, 12, true, true, glm::vec3(0.68f, 0.36f, 0.94f))),
	  jellySpot(ProceduralShapes::CreateSphere(0.14f, 10, 8, false, true, glm::vec3(0.88f, 0.16f, 0.52f))),
	  jellyTentaclePink(ProceduralShapes::CreateCylinder(0.045f, 1.35f, 8, true, glm::vec3(0.96f, 0.56f, 0.80f))),
	  jellyTentaclePurple(ProceduralShapes::CreateCylinder(0.045f, 1.35f, 8, true, glm::vec3(0.76f, 0.52f, 0.96f))),
	  archSegmentCoral(ProceduralShapes::CreateCylinder(0.62f, 0.58f, 1.48f, 12, true, glm::vec3(0.92f, 0.42f, 0.34f))),
	  archSegmentPurple(ProceduralShapes::CreateCylinder(0.62f, 0.58f, 1.48f, 12, true, glm::vec3(0.54f, 0.36f, 0.76f))),
	  brainCoralOrange(ProceduralShapes::CreateSphere(1.35f, 18, 12, true, true, glm::vec3(0.95f, 0.52f, 0.22f))),
	  brainCoralTeal(ProceduralShapes::CreateSphere(1.20f, 18, 12, true, true, glm::vec3(0.20f, 0.76f, 0.68f))),
	  brainCoralMagenta(ProceduralShapes::CreateSphere(1.10f, 18, 12, true, true, glm::vec3(0.86f, 0.28f, 0.58f))),
	  tubeCoralYellow(ProceduralShapes::CreateCylinder(0.22f, 0.28f, 1.65f, 12, true, glm::vec3(0.94f, 0.80f, 0.24f))),
	  tubeCoralPink(ProceduralShapes::CreateCylinder(0.20f, 0.26f, 1.45f, 12, true, glm::vec3(0.92f, 0.36f, 0.56f))),
	  tubeCoralBlue(ProceduralShapes::CreateCylinder(0.22f, 0.28f, 1.55f, 12, true, glm::vec3(0.26f, 0.62f, 0.92f))),
	  kelpSegment(ProceduralShapes::CreateBox(0.32f, 1.15f, 0.08f, glm::vec3(0.16f, 0.66f, 0.30f))),
	  kelpLeaf(ProceduralShapes::CreateBox(0.46f, 0.16f, 0.06f, glm::vec3(0.22f, 0.76f, 0.34f))),
	  signPost(ProceduralShapes::CreateCylinder(0.12f, 2.8f, 10, true, glm::vec3(0.50f, 0.34f, 0.18f))),
	  signBoard(ProceduralShapes::CreateBox(2.6f, 1.1f, 0.16f, glm::vec3(0.68f, 0.48f, 0.26f))),
	  signTrim(ProceduralShapes::CreateBox(2.35f, 0.86f, 0.20f, glm::vec3(0.90f, 0.82f, 0.62f)))
{
	auto makeWorldPos = [centerX, centerZ](float dx, float dz, float yOffset)
	{
		float wx = centerX + dx;
		float wz = centerZ + dz;
		return glm::vec3(wx, Terrain::getHeightAt(wx, wz) + yOffset, wz);
	};

	jellyfishList = {
		{ makeWorldPos( 0.0f,  0.0f, 5.2f), 0.0f, 1.6f, 1.4f, 1.15f, false },
		{ makeWorldPos(-5.5f, -3.5f, 6.4f), 1.2f, 1.4f, 1.8f, 1.00f, true  },
		{ makeWorldPos( 5.2f, -4.2f, 5.8f), 2.4f, 1.8f, 1.2f, 0.92f, false },
		{ makeWorldPos(-6.8f,  4.8f, 7.0f), 3.6f, 1.3f, 2.0f, 1.22f, false },
		{ makeWorldPos( 4.6f,  5.5f, 6.1f), 4.5f, 1.7f, 1.5f, 0.95f, true  },
		{ makeWorldPos(-1.8f,  7.4f, 5.4f), 5.3f, 1.5f, 1.3f, 0.88f, false },
		{ makeWorldPos( 7.5f,  0.8f, 7.4f), 0.8f, 1.2f, 1.9f, 1.10f, true  },
		{ makeWorldPos(-8.2f, -0.4f, 5.6f), 2.9f, 1.9f, 1.1f, 0.85f, false }
	};

	coralArches = {
		{ makeWorldPos( 0.0f, -6.5f, 0.0f),  0.20f, 1.15f, false },
		{ makeWorldPos(-7.8f,  2.5f, 0.0f),  1.15f, 0.95f, true  },
		{ makeWorldPos( 6.8f,  3.8f, 0.0f), -0.85f, 1.05f, false }
	};

	brainCorals = {
		{ makeWorldPos(-4.2f, -5.8f, -0.1f), 1.15f, 0 },
		{ makeWorldPos( 4.8f, -6.2f, -0.1f), 0.95f, 1 },
		{ makeWorldPos(-9.2f, -3.4f, -0.1f), 1.30f, 2 },
		{ makeWorldPos( 8.6f, -1.5f, -0.1f), 1.10f, 0 },
		{ makeWorldPos(-3.5f,  6.5f, -0.1f), 1.25f, 1 },
		{ makeWorldPos( 2.8f,  7.8f, -0.1f), 0.90f, 2 },
		{ makeWorldPos(-0.8f,  1.5f, -0.1f), 0.85f, 0 }
	};

	tubeClusters = {
		{ makeWorldPos(-6.2f, -6.5f, 0.0f), 1.10f, 0.4f, 0 },
		{ makeWorldPos( 6.4f, -4.5f, 0.0f), 0.95f, 1.2f, 1 },
		{ makeWorldPos(-8.5f,  5.8f, 0.0f), 1.20f, 2.1f, 2 },
		{ makeWorldPos( 5.5f,  7.2f, 0.0f), 1.05f, 0.8f, 0 },
		{ makeWorldPos(-2.6f, -2.8f, 0.0f), 0.85f, 1.7f, 1 },
		{ makeWorldPos( 3.2f,  2.4f, 0.0f), 1.00f, 2.6f, 2 }
	};

	kelpList = {
		{ makeWorldPos(-10.5f, -1.2f, 0.0f), 1.25f, 0.0f, 0.3f },
		{ makeWorldPos( -9.6f, -2.4f, 0.0f), 1.00f, 0.9f, 1.1f },
		{ makeWorldPos( -7.4f, -7.8f, 0.0f), 1.30f, 1.7f, 2.0f },
		{ makeWorldPos(  8.8f, -4.6f, 0.0f), 1.15f, 2.4f, 0.6f },
		{ makeWorldPos(  9.4f,  1.8f, 0.0f), 1.35f, 3.1f, 1.8f },
		{ makeWorldPos(  7.6f,  6.4f, 0.0f), 1.05f, 4.0f, 2.5f },
		{ makeWorldPos( -5.2f,  8.6f, 0.0f), 1.20f, 4.8f, 0.9f },
		{ makeWorldPos( -1.2f,  9.2f, 0.0f), 0.95f, 5.5f, 1.5f },
		{ makeWorldPos(  2.5f, -8.0f, 0.0f), 1.10f, 2.2f, 2.9f },
		{ makeWorldPos( -4.0f,  1.2f, 0.0f), 0.90f, 1.3f, 0.2f }
	};
}

void JellyfishFields::Update(float deltaTime)
{
	animTime += deltaTime;
}

void JellyfishFields::Draw(Shader& shader, Camera& camera)
{
	GLint alphaLoc = glGetUniformLocation(shader.ID, "objectAlpha");
	glUniform1f(alphaLoc, 1.0f);

	const float pi = 3.14159265f;

	float signX = centerPosition.x + 8.5f;
	float signZ = centerPosition.z - 8.5f;
	float signY = Terrain::getHeightAt(signX, signZ);
	glm::mat4 signRoot = glm::translate(glm::mat4(1.0f), glm::vec3(signX, signY, signZ));
	signRoot = glm::rotate(signRoot, glm::radians(-40.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	signPost.Draw(shader, camera, glm::translate(signRoot, glm::vec3(-0.9f, 1.4f, 0.0f)));
	signPost.Draw(shader, camera, glm::translate(signRoot, glm::vec3( 0.9f, 1.4f, 0.0f)));
	signBoard.Draw(shader, camera, glm::translate(signRoot, glm::vec3(0.0f, 2.35f, 0.0f)));
	signTrim.Draw(shader, camera, glm::translate(signRoot, glm::vec3(0.0f, 2.35f, 0.0f)));

	for (const auto& arch : coralArches)
	{
		glm::mat4 archRoot = glm::translate(glm::mat4(1.0f), arch.pos);
		archRoot = glm::rotate(archRoot, arch.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
		archRoot = glm::scale(archRoot, glm::vec3(arch.scale));

		const int segments = 9;
		const float radiusX = 3.4f;
		const float radiusY = 3.9f;

		for (int i = 0; i < segments; ++i)
		{
			float t = static_cast<float>(i) / static_cast<float>(segments - 1);
			float angle = 0.14f + t * (pi - 0.28f);
			float px = radiusX * std::cos(angle);
			float py = radiusY * std::sin(angle);
			float tx = -radiusX * std::sin(angle);
			float ty = radiusY * std::cos(angle);
			float rotZ = std::atan2(-tx, ty);

			glm::mat4 segModel = glm::translate(archRoot, glm::vec3(px, py, 0.0f));
			segModel = glm::rotate(segModel, rotZ, glm::vec3(0.0f, 0.0f, 1.0f));

			if (arch.isPurple)
			{
				archSegmentPurple.Draw(shader, camera, segModel);
			}
			else
			{
				archSegmentCoral.Draw(shader, camera, segModel);
			}
		}
	}

	for (const auto& coral : brainCorals)
	{
		glm::mat4 model = glm::translate(glm::mat4(1.0f), coral.pos);
		model = glm::scale(model, glm::vec3(coral.scale, coral.scale * 0.78f, coral.scale));
		if (coral.colorType == 0)
		{
			brainCoralOrange.Draw(shader, camera, model);
		}
		else if (coral.colorType == 1)
		{
			brainCoralTeal.Draw(shader, camera, model);
		}
		else
		{
			brainCoralMagenta.Draw(shader, camera, model);
		}
	}

	const float tubeOffsets[4][3] = {
		{  0.00f, 1.00f,  0.00f },
		{  0.42f, 0.76f,  0.22f },
		{ -0.38f, 0.85f,  0.26f },
		{  0.08f, 0.62f, -0.40f }
	};

	for (const auto& cluster : tubeClusters)
	{
		glm::mat4 clusterRoot = glm::translate(glm::mat4(1.0f), cluster.pos);
		clusterRoot = glm::rotate(clusterRoot, cluster.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
		clusterRoot = glm::scale(clusterRoot, glm::vec3(cluster.scale));

		for (int i = 0; i < 4; ++i)
		{
			float hScale = tubeOffsets[i][1];
			glm::mat4 tubeModel = glm::translate(
				clusterRoot,
				glm::vec3(tubeOffsets[i][0], 0.75f * hScale, tubeOffsets[i][2])
			);
			tubeModel = glm::scale(tubeModel, glm::vec3(1.0f, hScale, 1.0f));

			if (cluster.colorType == 0)
			{
				tubeCoralYellow.Draw(shader, camera, tubeModel);
			}
			else if (cluster.colorType == 1)
			{
				tubeCoralPink.Draw(shader, camera, tubeModel);
			}
			else
			{
				tubeCoralBlue.Draw(shader, camera, tubeModel);
			}
		}
	}

	for (const auto& kelp : kelpList)
	{
		glm::mat4 current = glm::translate(glm::mat4(1.0f), kelp.pos);
		current = glm::rotate(current, kelp.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
		current = glm::scale(current, glm::vec3(1.0f, kelp.heightScale, 1.0f));

		for (int s = 0; s < 5; ++s)
		{
			float swayZ = std::sin(animTime * 1.8f + kelp.phase + static_cast<float>(s) * 0.55f) * 0.14f;
			float swayX = std::cos(animTime * 1.3f + kelp.phase + static_cast<float>(s) * 0.45f) * 0.08f;
			current = glm::rotate(current, swayZ, glm::vec3(0.0f, 0.0f, 1.0f));
			current = glm::rotate(current, swayX, glm::vec3(1.0f, 0.0f, 0.0f));

			kelpSegment.Draw(shader, camera, glm::translate(current, glm::vec3(0.0f, 0.55f, 0.0f)));

			float side = (s % 2 == 0) ? 1.0f : -1.0f;
			glm::mat4 leafModel = glm::translate(current, glm::vec3(side * 0.30f, 0.65f, 0.0f));
			leafModel = glm::rotate(leafModel, side * -0.35f, glm::vec3(0.0f, 0.0f, 1.0f));
			kelpLeaf.Draw(shader, camera, leafModel);

			current = glm::translate(current, glm::vec3(0.0f, 1.05f, 0.0f));
		}
	}

	std::vector<glm::mat4> jellyRoots;
	jellyRoots.reserve(jellyfishList.size());

	for (const auto& jf : jellyfishList)
	{
		float bobY = std::sin(animTime * jf.speed + jf.phase) * 0.95f;
		float driftX = std::cos(animTime * jf.speed * 0.45f + jf.phase) * jf.driftRadius;
		float driftZ = std::sin(animTime * jf.speed * 0.35f + jf.phase * 1.3f) * jf.driftRadius;
		float tiltZ = std::cos(animTime * jf.speed * 0.7f + jf.phase) * 0.12f;

		glm::mat4 jRoot = glm::translate(
			glm::mat4(1.0f),
			jf.anchorPos + glm::vec3(driftX, bobY, driftZ)
		);
		jRoot = glm::rotate(jRoot, tiltZ, glm::vec3(0.0f, 0.0f, 1.0f));
		jRoot = glm::scale(jRoot, glm::vec3(jf.scale));
		jellyRoots.push_back(jRoot);

		for (int t = 0; t < 4; ++t)
		{
			float angle = static_cast<float>(t) * (pi * 0.5f) + 0.4f;
			float tx = 0.28f * std::cos(angle);
			float tz = 0.28f * std::sin(angle);
			float tentacleSway = std::sin(animTime * 3.2f + jf.phase + static_cast<float>(t)) * 0.18f;

			glm::mat4 tModel = glm::translate(jRoot, glm::vec3(tx, -0.02f, tz));
			tModel = glm::rotate(tModel, tentacleSway, glm::vec3(1.0f, 0.0f, 0.5f));
			tModel = glm::translate(tModel, glm::vec3(0.0f, -0.68f, 0.0f));

			if (jf.isPurple)
			{
				jellyTentaclePurple.Draw(shader, camera, tModel);
			}
			else
			{
				jellyTentaclePink.Draw(shader, camera, tModel);
			}
		}

		for (int s = 0; s < 3; ++s)
		{
			float sa = static_cast<float>(s) * (2.0f * pi / 3.0f);
			glm::mat4 spotModel = glm::translate(
				jRoot,
				glm::vec3(0.44f * std::cos(sa), 0.42f, 0.44f * std::sin(sa))
			);
			jellySpot.Draw(shader, camera, spotModel);
		}
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	glUniform1f(alphaLoc, 0.72f);

	for (size_t i = 0; i < jellyfishList.size(); ++i)
	{
		const auto& jf = jellyfishList[i];
		float pulse = 1.0f + 0.08f * std::sin(animTime * jf.speed * 2.0f + jf.phase);
		glm::mat4 bellModel = glm::scale(jellyRoots[i], glm::vec3(pulse, 1.0f / pulse, pulse));

		if (jf.isPurple)
		{
			jellyBellPurple.Draw(shader, camera, bellModel);
		}
		else
		{
			jellyBellPink.Draw(shader, camera, bellModel);
		}
	}

	glDepthMask(GL_TRUE);
	glDisable(GL_BLEND);
	glUniform1f(alphaLoc, 1.0f);
}