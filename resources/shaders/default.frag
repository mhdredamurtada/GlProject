#version 330 core

out vec4 FragColor;

in vec3 fragPos;
in vec3 fragNormal;
in vec3 fragColor;
in vec2 fragUV;

uniform sampler2D diffuse0;
uniform int useTexture;
uniform float objectAlpha;

uniform vec4 lightColor;
uniform vec3 lightPos;
uniform vec3 camPos;
uniform vec3 fogColor;
uniform float fogDensity;

void main()
{
	vec4 baseColor = vec4(fragColor, 1.0);
	if (useTexture == 1)
	{
		baseColor *= texture(diffuse0, fragUV);
	}

	vec3 norm = normalize(fragNormal);
	vec3 lightDir = normalize(lightPos);

	float ambient = 0.35;
	float diffuse = max(dot(norm, lightDir), 0.0);

	vec3 viewDir = normalize(camPos - fragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float specular = pow(max(dot(viewDir, reflectDir), 0.0), 16.0) * 0.15;

	vec3 litColor = baseColor.rgb * lightColor.rgb * (ambient + diffuse + specular);

	float distanceToCam = length(camPos - fragPos);
	float fogFactor = clamp(exp(-fogDensity * distanceToCam), 0.0, 1.0);

	vec3 finalColor = mix(fogColor, litColor, fogFactor);
	float alpha = (objectAlpha > 0.0) ? objectAlpha : 1.0;
	FragColor = vec4(finalColor, baseColor.a * alpha);
}