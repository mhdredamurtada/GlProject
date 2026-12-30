#include "Collision.h"
#include "scene/Terrain.h"
#include <algorithm>
#include <cmath>

Collision::Collision(float worldHalfExtent, float eyeMargin)
	: worldLimit(worldHalfExtent),
	  groundMargin(eyeMargin)
{
}

void Collision::AddBox(const glm::vec3& minBounds, const glm::vec3& maxBounds)
{
	colliders.push_back({ minBounds, maxBounds });
}

void Collision::AddBoxCenterSize(const glm::vec3& center, const glm::vec3& size)
{
	glm::vec3 half = size * 0.5f;
	colliders.push_back({ center - half, center + half });
}

void Collision::Clear()
{
	colliders.clear();
}

const std::vector<AABB>& Collision::GetColliders() const
{
	return colliders;
}

void Collision::AddRotatedWall(
	const glm::vec3& origin,
	float yawRadians,
	const glm::vec3& localStart,
	const glm::vec3& localEnd,
	float yMin,
	float yMax,
	float halfThickness,
	int segments
)
{
	segments = std::max(1, segments);
	float c = std::cos(yawRadians);
	float s = std::sin(yawRadians);

	for (int i = 0; i < segments; ++i)
	{
		float t0 = static_cast<float>(i) / static_cast<float>(segments);
		float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
		glm::vec3 p0 = glm::mix(localStart, localEnd, t0);
		glm::vec3 p1 = glm::mix(localStart, localEnd, t1);

		glm::vec3 w0(
			origin.x + p0.x * c + p0.z * s,
			origin.y,
			origin.z - p0.x * s + p0.z * c
		);
		glm::vec3 w1(
			origin.x + p1.x * c + p1.z * s,
			origin.y,
			origin.z - p1.x * s + p1.z * c
		);

		glm::vec3 minB(
			std::min(w0.x, w1.x) - halfThickness,
			origin.y + yMin,
			std::min(w0.z, w1.z) - halfThickness
		);
		glm::vec3 maxB(
			std::max(w0.x, w1.x) + halfThickness,
			origin.y + yMax,
			std::max(w0.z, w1.z) + halfThickness
		);

		AddBox(minB, maxB);
	}
}

void Collision::BuildSceneColliders()
{
	Clear();

	{
		float rx = -18.0f;
		float rz = -15.0f;
		float ry = Terrain::getHeightAt(rx, rz);
		glm::vec3 base(rx, ry, rz);

		AddBoxCenterSize(base + glm::vec3(0.0f, 0.48f, 0.0f), glm::vec3(7.2f, 0.96f, 7.2f));
		AddBoxCenterSize(base + glm::vec3(-2.45f, 4.4f, 0.0f), glm::vec3(0.75f, 7.8f, 0.75f));

		const float corners[4][2] = {
			{ -2.9f, -2.9f },
			{  2.9f, -2.9f },
			{ -2.9f,  2.9f },
			{  2.9f,  2.9f }
		};
		for (int i = 0; i < 4; ++i)
		{
			AddBoxCenterSize(base + glm::vec3(corners[i][0], 1.75f, corners[i][1]), glm::vec3(0.65f, 3.0f, 0.65f));
		}
	}

	{
		float px = 4.5f;
		float pz = -10.0f;
		float py = Terrain::getHeightAt(px, pz);
		glm::vec3 pBase(px, py, pz);

		AddBox(pBase + glm::vec3(-3.2f, 0.0f, -3.2f), pBase + glm::vec3( 3.2f, 3.2f, -2.6f));
		AddBox(pBase + glm::vec3(-3.2f, 0.0f, -2.6f), pBase + glm::vec3(-2.6f, 3.2f,  3.1f));
		AddBox(pBase + glm::vec3( 2.6f, 0.0f, -2.6f), pBase + glm::vec3( 3.2f, 3.2f,  3.1f));
		AddBox(pBase + glm::vec3(-3.1f, 0.0f,  2.6f), pBase + glm::vec3(-1.05f, 3.2f, 3.2f));
		AddBox(pBase + glm::vec3( 1.05f, 0.0f, 2.6f), pBase + glm::vec3( 3.1f, 3.2f,  3.2f));
		AddBox(pBase + glm::vec3(-3.2f, 3.2f, -3.2f), pBase + glm::vec3( 3.2f, 8.6f,  3.2f));
	}

	{
		float rkx = -6.0f;
		float rkz = -10.0f;
		float rky = Terrain::getHeightAt(rkx, rkz);
		glm::vec3 rBase(rkx, rky, rkz);

		AddBoxCenterSize(rBase + glm::vec3(0.0f, 1.55f, 0.0f), glm::vec3(6.0f, 3.1f, 6.0f));
	}

	{
		float kx = 14.0f;
		float kz = 8.0f;
		float ky = Terrain::getHeightAt(kx, kz);
		glm::vec3 kBase(kx, ky, kz);
		float kYaw = glm::radians(-20.0f);

		AddRotatedWall(kBase, kYaw, glm::vec3(-6.0f, 0.0f, -4.45f), glm::vec3( 6.0f, 0.0f, -4.45f), 0.0f, 4.7f, 0.25f, 6);
		AddRotatedWall(kBase, kYaw, glm::vec3(-5.95f, 0.0f, -4.45f), glm::vec3(-5.95f, 0.0f,  4.45f), 0.0f, 4.7f, 0.25f, 5);
		AddRotatedWall(kBase, kYaw, glm::vec3( 5.95f, 0.0f, -4.45f), glm::vec3( 5.95f, 0.0f,  4.45f), 0.0f, 4.7f, 0.25f, 5);
		AddRotatedWall(kBase, kYaw, glm::vec3(-5.95f, 0.0f,  4.45f), glm::vec3(-1.75f, 0.0f,  4.45f), 0.0f, 4.7f, 0.25f, 3);
		AddRotatedWall(kBase, kYaw, glm::vec3( 1.75f, 0.0f,  4.45f), glm::vec3( 5.95f, 0.0f,  4.45f), 0.0f, 4.7f, 0.25f, 3);

		AddRotatedWall(kBase, kYaw, glm::vec3(-6.0f, 0.0f, -2.2f), glm::vec3(6.0f, 0.0f, -2.2f), 4.5f, 7.2f, 2.6f, 4);
		AddRotatedWall(kBase, kYaw, glm::vec3(-6.0f, 0.0f,  2.2f), glm::vec3(6.0f, 0.0f,  2.2f), 4.5f, 7.2f, 2.6f, 4);
	}

	{
		float hx = 22.0f;
		float hz = -22.0f;
		float hy = Terrain::getHeightAt(hx, hz);
		glm::vec3 hBase(hx, hy, hz);

		AddBoxCenterSize(hBase + glm::vec3(-2.0f, 0.90f, 0.0f), glm::vec3(10.4f, 1.80f, 3.4f));
		AddBoxCenterSize(hBase + glm::vec3( 3.2f, 0.90f, 0.0f), glm::vec3(3.4f, 1.80f, 11.2f));
		AddBoxCenterSize(hBase + glm::vec3(-4.8f, 3.15f, -0.35f), glm::vec3(2.1f, 2.8f, 2.1f));
		AddBoxCenterSize(hBase + glm::vec3( 3.35f, 2.65f, -3.15f), glm::vec3(2.3f, 2.1f, 2.0f));
	}

	{
		float jx = -25.0f;
		float jz = 18.0f;
		const float brainOffsets[5][2] = {
			{ -4.2f, -5.8f },
			{  4.8f, -6.2f },
			{ -9.2f, -3.4f },
			{  8.6f, -1.5f },
			{ -3.5f,  6.5f }
		};
		for (int i = 0; i < 5; ++i)
		{
			float wx = jx + brainOffsets[i][0];
			float wz = jz + brainOffsets[i][1];
			float wy = Terrain::getHeightAt(wx, wz);
			AddBoxCenterSize(glm::vec3(wx, wy + 0.65f, wz), glm::vec3(2.2f, 1.3f, 2.2f));
		}
	}
}

bool Collision::PointIntersectsAABB(const glm::vec3& point, float radius, const AABB& box)
{
	glm::vec3 closest(
		std::clamp(point.x, box.min.x, box.max.x),
		std::clamp(point.y, box.min.y, box.max.y),
		std::clamp(point.z, box.min.z, box.max.z)
	);
	glm::vec3 diff = point - closest;
	return glm::dot(diff, diff) < (radius * radius);
}

bool Collision::IntersectsAny(const glm::vec3& point, float radius) const
{
	for (const auto& box : colliders)
	{
		if (PointIntersectsAABB(point, radius, box))
		{
			return true;
		}
	}
	return false;
}

void Collision::ResolveCameraCollision(glm::vec3& camPos, const glm::vec3& prevPos, float radius) const
{
	glm::vec3 target = camPos;
	target.x = std::clamp(target.x, -worldLimit, worldLimit);
	target.z = std::clamp(target.z, -worldLimit, worldLimit);

	glm::vec3 resolved = prevPos;

	glm::vec3 tryX(target.x, resolved.y, resolved.z);
	if (!IntersectsAny(tryX, radius))
	{
		resolved.x = target.x;
	}

	glm::vec3 tryZ(resolved.x, resolved.y, target.z);
	if (!IntersectsAny(tryZ, radius))
	{
		resolved.z = target.z;
	}

	glm::vec3 tryY(resolved.x, target.y, resolved.z);
	if (!IntersectsAny(tryY, radius))
	{
		resolved.y = target.y;
	}

	for (const auto& box : colliders)
	{
		if (!PointIntersectsAABB(resolved, radius, box))
		{
			continue;
		}

		glm::vec3 closest(
			std::clamp(resolved.x, box.min.x, box.max.x),
			std::clamp(resolved.y, box.min.y, box.max.y),
			std::clamp(resolved.z, box.min.z, box.max.z)
		);
		glm::vec3 diff = resolved - closest;
		float dist = glm::length(diff);
		if (dist > 0.0001f)
		{
			resolved = closest + (diff / dist) * radius;
		}
		else
		{
			resolved.y = box.max.y + radius;
		}
	}

	resolved.x = std::clamp(resolved.x, -worldLimit, worldLimit);
	resolved.z = std::clamp(resolved.z, -worldLimit, worldLimit);

	float minFloorY = Terrain::getHeightAt(resolved.x, resolved.z) + groundMargin;
	if (resolved.y < minFloorY)
	{
		resolved.y = minFloorY;
	}

	camPos = resolved;
}