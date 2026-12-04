#version 330 core

uniform sampler2DArray TextureArray;
uniform int uFrameCount;

in vec2 vUV;
in vec4 vColor;
in float vLifeRatio;
in float vFogDistance;
uniform bool FogEnabled = false;
uniform vec4 FogColor;
uniform float FogDensity;
uniform int FogMode;
uniform float FogStart;
uniform float FogEnd;

float ParticleFogFactor(float C)
{
    if (!FogEnabled) return 0.0;
    if (C >= FogEnd) return 1.0;
    if (C <= FogStart) return 0.0;
    if (FogMode == 1) return clamp(1.0 - exp(-FogDensity * C), 0.0, 1.0);
    if (FogMode == 2) return clamp(1.0 - exp(-FogDensity * FogDensity * C * C), 0.0, 1.0);
    return clamp((C - FogStart) / max(FogEnd - FogStart, 0.0001), 0.0, 1.0);
}

out vec4 FragColor;

void main()
{
    float layer = clamp(floor(vLifeRatio * float(uFrameCount)), 0.0, float(uFrameCount - 1));
    vec4 tex = texture(TextureArray, vec3(vUV, layer));

    FragColor = tex * vColor;
    FragColor.rgb = mix(FragColor.rgb, FogColor.rgb, ParticleFogFactor(vFogDistance));

    if (FragColor.a < 0.01)
        discard;
}