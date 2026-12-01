#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <cmath>
#include <iostream>

struct Particle {
    glm::vec3 pos;
    glm::vec3 vel;
    float life;      // tempo restante, em segundos
    float maxLife;   // tempo total ao nascer
    float size;      // tamanho atual
    glm::vec4 color; // cor atual (alpha incluído)
};

struct ParticleGPU {
    glm::vec4 posSize; // xyz = centro, w = tamanho
    glm::vec4 color;
    float lifeRatio;   // 0.0 (nasceu) -> 1.0 (morrendo)
};

struct ParticleConfig {
    glm::vec3 origin = glm::vec3(0.0f);
    float emitRadius = 0.5f;
    float rate = 150.0f;
    float lifeMin = 0.6f;
    float lifeMax = 1.2f;
    glm::vec3 velMin = glm::vec3(-0.4f, 2.0f, -0.4f);
    glm::vec3 velMax = glm::vec3(0.4f, 4.0f, 0.4f);
    glm::vec3 gravity = glm::vec3(0.0f, 1.0f, 0.0f);
    float sizeStart = 1.2f;
    float sizeEnd = 0.2f;
    glm::vec4 colorStart = glm::vec4(1.0f, 0.7f, 0.2f, 0.9f);
    glm::vec4 colorEnd = glm::vec4(0.8f, 0.1f, 0.0f, 0.0f);
    bool additive = true; // true = fogo (aditivo); false = fumaça (alpha)
};

class CParticleSystem
{
public:
    CParticleSystem(unsigned int maxParticles = 3000);
    ~CParticleSystem();

    void Update(float deltaTime, const glm::vec3& cameraPos);
    void Draw();
    void Burst(const glm::vec3& pos, int count);

    // Carrega vários PNGs soltos (mesmo tamanho) para uma única textura em camadas
    static GLuint LoadTextureArray(const std::vector<std::string>& paths, bool pixelated = true);

    ParticleConfig config;
    size_t GetActiveCount() const { return particles.size(); }

private:
    unsigned int MAX_PARTICLES;
    std::vector<Particle> particles;
    std::vector<ParticleGPU> gpuData;

    float spawnAcc;
    GLuint vao, quadVBO, instanceVBO;

    std::mt19937 rng;
    float Rand(float minVal, float maxVal);
    void SpawnParticle(const glm::vec3& spawnOrigin);
};