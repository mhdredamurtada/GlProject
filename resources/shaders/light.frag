#version 330 core

out vec4 FragColor;

uniform vec4 lightColor = vec4(1.0, 1.0, 0.85, 1.0);

void main()
{
    // Emissive color unaffected by scene lighting or shadows
    FragColor = lightColor;
}