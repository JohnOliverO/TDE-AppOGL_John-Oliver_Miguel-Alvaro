#version 330 core

layout (location = 0) in vec2 corner;
layout (location = 1) in vec4 posSize;
layout (location = 2) in vec4 color;
layout (location = 3) in float lifeRatio;

uniform mat4 view;
uniform mat4 projection;

out vec2 vUV;
out vec4 vColor;
out float vLifeRatio;
out float vFogDistance;

void main()
{
    vec3 right = vec3(view[0][0], view[1][0], view[2][0]);
    vec3 up    = vec3(view[0][1], view[1][1], view[2][1]);

    vec3 worldPos = posSize.xyz + (right * corner.x + up * corner.y) * posSize.w;

    gl_Position = projection * view * vec4(worldPos, 1.0);
    vUV = corner + 0.5;
    vColor = color;
    vLifeRatio = lifeRatio;
    vFogDistance = length((view * vec4(worldPos, 1.0)).xyz);
}