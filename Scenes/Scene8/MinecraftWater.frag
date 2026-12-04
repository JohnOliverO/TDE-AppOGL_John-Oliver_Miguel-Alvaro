#version 330 core
in vec2 TexCoord;
in vec3 WorldPos;
out vec4 FragColor;

uniform sampler2D uDiffuseMap;
uniform sampler2D uDetailMap;
uniform samplerCube uEnvironment;
uniform vec3 cameraPos;
uniform bool FogEnabled = false;
uniform vec4 FogColor;
uniform float FogDensity;
uniform int FogMode;
uniform float FogStart;
uniform float FogEnd;

float CalculateFogFactor(float C)
{
    if (!FogEnabled) return 0.0;
    if (C >= FogEnd) return 1.0;
    if (C <= FogStart) return 0.0;
    if (FogMode == 1) return clamp(1.0 - exp(-FogDensity * C), 0.0, 1.0);
    if (FogMode == 2) return clamp(1.0 - exp(-FogDensity * FogDensity * C * C), 0.0, 1.0);
    return clamp((C - FogStart) / max(FogEnd - FogStart, 0.0001), 0.0, 1.0);
}

void main()
{
    vec3 base = texture(uDiffuseMap, TexCoord).rgb;
    // Multitexturing: mix two independent 2D textures before environment mapping.
    vec3 detail = texture(uDetailMap, TexCoord * 2.0).rgb;
    base = mix(base, detail, 0.35);
    // The exported pond is a horizontal plane in the XZ plane.
    vec3 N = vec3(0.0, 1.0, 0.0);
    vec3 I = normalize(WorldPos - cameraPos);
    bool aboveWater = dot(I, N) <= 0.0;
    if (!aboveWater) N = -N;

    vec3 R = reflect(I, N);
    float eta = aboveWater ? (1.0 / 1.333) : 1.333;
    vec3 T = refract(I, N, eta);
    float cosine = clamp(dot(-I, N), 0.0, 1.0);
    // Schlick approximation: reflection increases at grazing angles.
    float fresnel = 0.0204 + 0.9796 * pow(1.0 - cosine, 5.0);
    vec3 reflected = texture(uEnvironment, R).rgb;
    bool tir = dot(T, T) < 0.00001;
    vec3 refracted = reflected;
    if (!tir) refracted = texture(uEnvironment, T).rgb;
    if (tir) fresnel = 1.0;

    vec3 transmitted = mix(base, refracted, 0.16);
    // Keep the original Minecraft texture visible at all viewing angles.
    float reflectionWeight = clamp(0.08 + 0.80 * fresnel, 0.0, 1.0);
    vec3 waterColor = mix(transmitted, reflected, reflectionWeight);
    float alpha = mix(0.76, 0.96, fresnel);
    float fog = CalculateFogFactor(distance(cameraPos, WorldPos));
    FragColor = vec4(mix(waterColor, FogColor.rgb, fog), alpha);
}


