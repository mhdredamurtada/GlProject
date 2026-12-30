#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec3 Color;
in vec2 TexCoord;

uniform sampler2D diffuse0;
uniform int hasTexture = 1;
uniform vec4 lightColor = vec4(0.85, 0.95, 1.0, 1.0);
uniform vec3 lightPos = vec3(0.0, 35.0, 0.0);
uniform vec3 camPos = vec3(0.0, 10.0, 30.0);
uniform float uAlpha = 1.0;

void main()
{
    vec3 norm = normalize(Normal);
    if (length(norm) < 0.001) norm = vec3(0.0, 1.0, 0.0);

    vec3 texColor = (hasTexture != 0) ? texture(diffuse0, TexCoord).rgb : vec3(1.0);
    vec3 baseAlbedo = texColor * Color;

    // Ambient + diffuse + subtle underwater specular
    float ambientStrength = 0.42;
    vec3 ambient = ambientStrength * lightColor.rgb;

    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor.rgb * 0.72;

    vec3 viewDir = normalize(camPos - FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 24.0);
    vec3 specular = spec * lightColor.rgb * 0.18;

    // Subtle underwater depth tint
    vec3 lit = baseAlbedo * (ambient + diffuse) + specular;
    vec3 waterTint = vec3(0.05, 0.28, 0.44);
    float dist = length(camPos - FragPos);
    float fogFactor = clamp((dist - 65.0) / 160.0, 0.0, 0.45);
    vec3 finalColor = mix(lit, waterTint, fogFactor);

    FragColor = vec4(finalColor, clamp(uAlpha, 0.0, 1.0));
}