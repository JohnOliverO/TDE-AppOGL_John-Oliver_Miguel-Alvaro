#version 330 core

uniform sampler2D uDepthMap;
uniform float nearP;
uniform float farP;

in vec2 uv;
out vec4 FragColor;

void main()
{
    float d = texture(uDepthMap, uv).r;
    float z = d * 2.0 - 1.0;
    float linear = (2.0 * nearP * farP) / (farP + nearP - z * (farP - nearP));
    FragColor = vec4(vec3(linear / farP), 1.0);
}