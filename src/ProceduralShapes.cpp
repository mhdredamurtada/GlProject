#include "ProceduralShapes.h"
#include <cmath>
#include <algorithm>

namespace ProceduralShapes
{
	static constexpr float PI = 3.14159265358979323846f;

	Mesh CreateBox(
		float width,
		float height,
		float depth,
		glm::vec3 color,
		std::vector<Texture> textures,
		float uvScale
	)
	{
		float hx = width * 0.5f;
		float hy = height * 0.5f;
		float hz = depth * 0.5f;

		float uX = width * uvScale;
		float uY = height * uvScale;
		float uZ = depth * uvScale;

		std::vector<Vertex> vertices = {
			{ glm::vec3(-hx, -hy,  hz), glm::vec3( 0.0f,  0.0f,  1.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3( hx, -hy,  hz), glm::vec3( 0.0f,  0.0f,  1.0f), color, glm::vec2(uX,   0.0f) },
			{ glm::vec3( hx,  hy,  hz), glm::vec3( 0.0f,  0.0f,  1.0f), color, glm::vec2(uX,   uY)   },
			{ glm::vec3(-hx,  hy,  hz), glm::vec3( 0.0f,  0.0f,  1.0f), color, glm::vec2(0.0f, uY)   },

			{ glm::vec3( hx, -hy, -hz), glm::vec3( 0.0f,  0.0f, -1.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3(-hx, -hy, -hz), glm::vec3( 0.0f,  0.0f, -1.0f), color, glm::vec2(uX,   0.0f) },
			{ glm::vec3(-hx,  hy, -hz), glm::vec3( 0.0f,  0.0f, -1.0f), color, glm::vec2(uX,   uY)   },
			{ glm::vec3( hx,  hy, -hz), glm::vec3( 0.0f,  0.0f, -1.0f), color, glm::vec2(0.0f, uY)   },

			{ glm::vec3( hx, -hy,  hz), glm::vec3( 1.0f,  0.0f,  0.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3( hx, -hy, -hz), glm::vec3( 1.0f,  0.0f,  0.0f), color, glm::vec2(uZ,   0.0f) },
			{ glm::vec3( hx,  hy, -hz), glm::vec3( 1.0f,  0.0f,  0.0f), color, glm::vec2(uZ,   uY)   },
			{ glm::vec3( hx,  hy,  hz), glm::vec3( 1.0f,  0.0f,  0.0f), color, glm::vec2(0.0f, uY)   },

			{ glm::vec3(-hx, -hy, -hz), glm::vec3(-1.0f,  0.0f,  0.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3(-hx, -hy,  hz), glm::vec3(-1.0f,  0.0f,  0.0f), color, glm::vec2(uZ,   0.0f) },
			{ glm::vec3(-hx,  hy,  hz), glm::vec3(-1.0f,  0.0f,  0.0f), color, glm::vec2(uZ,   uY)   },
			{ glm::vec3(-hx,  hy, -hz), glm::vec3(-1.0f,  0.0f,  0.0f), color, glm::vec2(0.0f, uY)   },

			{ glm::vec3(-hx,  hy,  hz), glm::vec3( 0.0f,  1.0f,  0.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3( hx,  hy,  hz), glm::vec3( 0.0f,  1.0f,  0.0f), color, glm::vec2(uX,   0.0f) },
			{ glm::vec3( hx,  hy, -hz), glm::vec3( 0.0f,  1.0f,  0.0f), color, glm::vec2(uX,   uZ)   },
			{ glm::vec3(-hx,  hy, -hz), glm::vec3( 0.0f,  1.0f,  0.0f), color, glm::vec2(0.0f, uZ)   },

			{ glm::vec3(-hx, -hy, -hz), glm::vec3( 0.0f, -1.0f,  0.0f), color, glm::vec2(0.0f, 0.0f) },
			{ glm::vec3( hx, -hy, -hz), glm::vec3( 0.0f, -1.0f,  0.0f), color, glm::vec2(uX,   0.0f) },
			{ glm::vec3( hx, -hy,  hz), glm::vec3( 0.0f, -1.0f,  0.0f), color, glm::vec2(uX,   uZ)   },
			{ glm::vec3(-hx, -hy,  hz), glm::vec3( 0.0f, -1.0f,  0.0f), color, glm::vec2(0.0f, uZ)   }
		};

		std::vector<GLuint> indices;
		indices.reserve(36);
		for (GLuint face = 0; face < 6; ++face)
		{
			GLuint base = face * 4;
			indices.push_back(base + 0);
			indices.push_back(base + 1);
			indices.push_back(base + 2);
			indices.push_back(base + 0);
			indices.push_back(base + 2);
			indices.push_back(base + 3);
		}

		return Mesh(vertices, indices, textures);
	}

	Mesh CreateCylinder(
		float radius,
		float height,
		int segments,
		bool capped,
		glm::vec3 color,
		std::vector<Texture> textures
	)
	{
		return CreateCylinder(radius, radius, height, segments, capped, color, textures);
	}

	Mesh CreateCylinder(
		float bottomRadius,
		float topRadius,
		float height,
		int segments,
		bool capped,
		glm::vec3 color,
		std::vector<Texture> textures
	)
	{
		segments = std::max(3, segments);
		float halfH = height * 0.5f;
		float radiusDiff = bottomRadius - topRadius;

		std::vector<Vertex> vertices;
		std::vector<GLuint> indices;

		GLuint sideStart = static_cast<GLuint>(vertices.size());
		for (int i = 0; i <= segments; ++i)
		{
			float u = static_cast<float>(i) / static_cast<float>(segments);
			float theta = u * 2.0f * PI;
			float c = std::cos(theta);
			float s = std::sin(theta);

			glm::vec3 normal = glm::normalize(glm::vec3(height * c, radiusDiff, height * s));

			vertices.push_back({
				glm::vec3(bottomRadius * c, -halfH, bottomRadius * s),
				normal,
				color,
				glm::vec2(u, 0.0f)
			});

			vertices.push_back({
				glm::vec3(topRadius * c, halfH, topRadius * s),
				normal,
				color,
				glm::vec2(u, 1.0f)
			});
		}

		for (int i = 0; i < segments; ++i)
		{
			GLuint b0 = sideStart + static_cast<GLuint>(i * 2);
			GLuint t0 = b0 + 1;
			GLuint b1 = b0 + 2;
			GLuint t1 = b0 + 3;

			indices.push_back(b0);
			indices.push_back(t0);
			indices.push_back(b1);

			indices.push_back(t0);
			indices.push_back(t1);
			indices.push_back(b1);
		}

		if (capped && topRadius > 0.0f)
		{
			GLuint centerIndex = static_cast<GLuint>(vertices.size());
			vertices.push_back({
				glm::vec3(0.0f, halfH, 0.0f),
				glm::vec3(0.0f, 1.0f, 0.0f),
				color,
				glm::vec2(0.5f, 0.5f)
			});

			GLuint rimStart = static_cast<GLuint>(vertices.size());
			for (int i = 0; i <= segments; ++i)
			{
				float theta = (static_cast<float>(i) / static_cast<float>(segments)) * 2.0f * PI;
				float c = std::cos(theta);
				float s = std::sin(theta);

				vertices.push_back({
					glm::vec3(topRadius * c, halfH, topRadius * s),
					glm::vec3(0.0f, 1.0f, 0.0f),
					color,
					glm::vec2(0.5f + 0.5f * c, 0.5f + 0.5f * s)
				});
			}

			for (int i = 0; i < segments; ++i)
			{
				indices.push_back(centerIndex);
				indices.push_back(rimStart + static_cast<GLuint>(i + 1));
				indices.push_back(rimStart + static_cast<GLuint>(i));
			}
		}

		if (capped && bottomRadius > 0.0f)
		{
			GLuint centerIndex = static_cast<GLuint>(vertices.size());
			vertices.push_back({
				glm::vec3(0.0f, -halfH, 0.0f),
				glm::vec3(0.0f, -1.0f, 0.0f),
				color,
				glm::vec2(0.5f, 0.5f)
			});

			GLuint rimStart = static_cast<GLuint>(vertices.size());
			for (int i = 0; i <= segments; ++i)
			{
				float theta = (static_cast<float>(i) / static_cast<float>(segments)) * 2.0f * PI;
				float c = std::cos(theta);
				float s = std::sin(theta);

				vertices.push_back({
					glm::vec3(bottomRadius * c, -halfH, bottomRadius * s),
					glm::vec3(0.0f, -1.0f, 0.0f),
					color,
					glm::vec2(0.5f + 0.5f * c, 0.5f + 0.5f * s)
				});
			}

			for (int i = 0; i < segments; ++i)
			{
				indices.push_back(centerIndex);
				indices.push_back(rimStart + static_cast<GLuint>(i));
				indices.push_back(rimStart + static_cast<GLuint>(i + 1));
			}
		}

		return Mesh(vertices, indices, textures);
	}

	Mesh CreateSphere(
		float radius,
		int sectors,
		int stacks,
		bool hemisphere,
		bool capHemisphere,
		glm::vec3 color,
		std::vector<Texture> textures
	)
	{
		sectors = std::max(3, sectors);
		stacks = std::max(2, stacks);

		std::vector<Vertex> vertices;
		std::vector<GLuint> indices;

		float maxPhi = hemisphere ? (PI * 0.5f) : PI;

		for (int i = 0; i <= stacks; ++i)
		{
			float v = static_cast<float>(i) / static_cast<float>(stacks);
			float phi = (PI * 0.5f) - v * maxPhi;
			float cosPhi = std::cos(phi);
			float sinPhi = std::sin(phi);

			for (int j = 0; j <= sectors; ++j)
			{
				float u = static_cast<float>(j) / static_cast<float>(sectors);
				float theta = u * 2.0f * PI;
				float cosTheta = std::cos(theta);
				float sinTheta = std::sin(theta);

				glm::vec3 normal(cosPhi * cosTheta, sinPhi, cosPhi * sinTheta);
				glm::vec3 pos = normal * radius;

				vertices.push_back({
					pos,
					normal,
					color,
					glm::vec2(u, 1.0f - v)
				});
			}
		}

		int ringCount = sectors + 1;
		for (int i = 0; i < stacks; ++i)
		{
			for (int j = 0; j < sectors; ++j)
			{
				GLuint k1 = static_cast<GLuint>(i * ringCount + j);
				GLuint k2 = static_cast<GLuint>((i + 1) * ringCount + j);

				if (i != 0)
				{
					indices.push_back(k1);
					indices.push_back(k1 + 1);
					indices.push_back(k2);
				}

				if (hemisphere || i != (stacks - 1))
				{
					indices.push_back(k1 + 1);
					indices.push_back(k2 + 1);
					indices.push_back(k2);
				}
			}
		}

		if (hemisphere && capHemisphere)
		{
			GLuint centerIndex = static_cast<GLuint>(vertices.size());
			vertices.push_back({
				glm::vec3(0.0f, 0.0f, 0.0f),
				glm::vec3(0.0f, -1.0f, 0.0f),
				color,
				glm::vec2(0.5f, 0.5f)
			});

			GLuint rimStart = static_cast<GLuint>(vertices.size());
			for (int j = 0; j <= sectors; ++j)
			{
				float theta = (static_cast<float>(j) / static_cast<float>(sectors)) * 2.0f * PI;
				float c = std::cos(theta);
				float s = std::sin(theta);

				vertices.push_back({
					glm::vec3(radius * c, 0.0f, radius * s),
					glm::vec3(0.0f, -1.0f, 0.0f),
					color,
					glm::vec2(0.5f + 0.5f * c, 0.5f + 0.5f * s)
				});
			}

			for (int j = 0; j < sectors; ++j)
			{
				indices.push_back(centerIndex);
				indices.push_back(rimStart + static_cast<GLuint>(j));
				indices.push_back(rimStart + static_cast<GLuint>(j + 1));
			}
		}

		return Mesh(vertices, indices, textures);
	}

	Mesh CreateCone(
		float radius,
		float height,
		int segments,
		bool capped,
		glm::vec3 color,
		std::vector<Texture> textures
	)
	{
		return CreateCylinder(radius, 0.0f, height, segments, capped, color, textures);
	}

	Mesh CreateGrid(
		float width,
		float depth,
		int subdivisionsX,
		int subdivisionsZ,
		glm::vec3 color,
		std::vector<Texture> textures,
		std::function<float(float, float)> heightFunc,
		float uvScale
	)
	{
		subdivisionsX = std::max(1, subdivisionsX);
		subdivisionsZ = std::max(1, subdivisionsZ);

		float halfW = width * 0.5f;
		float halfD = depth * 0.5f;
		float stepX = width / static_cast<float>(subdivisionsX);
		float stepZ = depth / static_cast<float>(subdivisionsZ);
		float eps = std::min(stepX, stepZ) * 0.5f;

		std::vector<Vertex> vertices;
		vertices.reserve(static_cast<size_t>((subdivisionsX + 1) * (subdivisionsZ + 1)));

		for (int iz = 0; iz <= subdivisionsZ; ++iz)
		{
			float tz = static_cast<float>(iz) / static_cast<float>(subdivisionsZ);
			float z = -halfD + tz * depth;

			for (int ix = 0; ix <= subdivisionsX; ++ix)
			{
				float tx = static_cast<float>(ix) / static_cast<float>(subdivisionsX);
				float x = -halfW + tx * width;

				float y = 0.0f;
				glm::vec3 normal(0.0f, 1.0f, 0.0f);

				if (heightFunc)
				{
					y = heightFunc(x, z);
					float hL = heightFunc(x - eps, z);
					float hR = heightFunc(x + eps, z);
					float hD = heightFunc(x, z - eps);
					float hU = heightFunc(x, z + eps);
					normal = glm::normalize(glm::vec3(hL - hR, 2.0f * eps, hD - hU));
				}

				vertices.push_back({
					glm::vec3(x, y, z),
					normal,
					color,
					glm::vec2(tx * uvScale, tz * uvScale)
				});
			}
		}

		std::vector<GLuint> indices;
		indices.reserve(static_cast<size_t>(subdivisionsX * subdivisionsZ * 6));

		int rowStride = subdivisionsX + 1;
		for (int iz = 0; iz < subdivisionsZ; ++iz)
		{
			for (int ix = 0; ix < subdivisionsX; ++ix)
			{
				GLuint v00 = static_cast<GLuint>(iz * rowStride + ix);
				GLuint v10 = v00 + 1;
				GLuint v01 = static_cast<GLuint>((iz + 1) * rowStride + ix);
				GLuint v11 = v01 + 1;

				indices.push_back(v00);
				indices.push_back(v01);
				indices.push_back(v10);

				indices.push_back(v10);
				indices.push_back(v01);
				indices.push_back(v11);
			}
		}

		return Mesh(vertices, indices, textures);
	}
}

 