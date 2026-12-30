#ifndef COLLISION_H
#define COLLISION_H

#include <vector>
#include <glm/glm.hpp>

struct AABB
{
	glm::vec3 min;
	glm::vec3 max;
};

class Collision
{
public:
	Collision(float worldHalfExtent = 58.0f, float eyeMargin = 1.0f);

	void AddBox(const glm::vec3& minBounds, const glm::vec3& maxBounds);
	void AddBoxCenterSize(const glm::vec3& center, const glm::vec3& size);
	void Clear();

	void BuildSceneColliders();

	bool IntersectsAny(const glm::vec3& point, float radius) const;
	void ResolveCameraCollision(glm::vec3& camPos, const glm::vec3& prevPos, float radius = 0.6f) const;

	const std::vector<AABB>& GetColliders() const;

private:
	void AddRotatedWall(
		const glm::vec3& origin,
		float yawRadians,
		const glm::vec3& localStart,
		const glm::vec3& localEnd,
		float yMin,
		float yMax,
		float halfThickness,
		int segments
	);

	static bool PointIntersectsAABB(const glm::vec3& point, float radius, const AABB& box);

	std::vector<AABB> colliders;
	float worldLimit;
	float groundMargin;
};

#endif