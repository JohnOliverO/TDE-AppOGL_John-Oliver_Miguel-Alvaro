#version 330 core

uniform sampler2DArray TextureArray;
uniform int uFrameCount;

in vec2 vUV;
in vec4 vColor;
in float vLifeRatio;

out vec4 FragColor;

void main()
{
    float layer = clamp(floor(vLifeRatio * float(uFrameCount)), 0.0, float(uFrameCount - 1));
    vec4 tex = texture(TextureArray, vec3(vUV, layer));

    FragColor = tex * vColor;

    if (FragColor.a < 0.01)
        discard;
}