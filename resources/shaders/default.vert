#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex;

out vec3 fragPos;
out vec3 fragNormal;
out vec3 fragColor;
out vec2 fragUV;

uniform mat4 camMatrix;
uniform mat4 model;
uniform mat4 translation;
uniform mat4 rotation;
uniform mat4 scale;

void main()
{
	mat4 worldMatrix = model * translation * rotation * scale;
	vec4 worldPos = worldMatrix * vec4(aPos, 1.0);

	fragPos = worldPos.xyz;
	fragNormal = normalize(transpose(inverse(mat3(worldMatrix))) * aNormal);
	fragColor = aColor;
	fragUV = aTex;

	gl_Position = camMatrix * worldPos;
}