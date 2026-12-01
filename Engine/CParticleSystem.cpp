#include "CParticleSystem.h"
#include "Engine/stb_image.h"

CParticleSystem::CParticleSystem(unsigned int maxParticles)
    : MAX_PARTICLES(maxParticles), spawnAcc(0.0f), vao(0), quadVBO(0), instanceVBO(0)
{
    std::random_device rd;
    rng.seed(rd());

    particles.reserve(MAX_PARTICLES);
    gpuData.reserve(MAX_PARTICLES);

    float quadVertices[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
        -0.5f,  0.5f,
         0.5f,  0.5f
    };

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &quadVBO);
    glGenBuffers(1, &instanceVBO);

    glBindVertexArray(vao);

    // Location 0: vértices do quad
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    // VBO de instâncias
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, MAX_PARTICLES * sizeof(ParticleGPU), nullptr, GL_DYNAMIC_DRAW);

    // Location 1: posSize
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleGPU), (void*)offsetof(ParticleGPU, posSize));
    glVertexAttribDivisor(1, 1);

    // Location 2: color
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(ParticleGPU), (void*)offsetof(ParticleGPU, color));
    glVertexAttribDivisor(2, 1);

    // Location 3: lifeRatio (0.0 -> 1.0)
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(ParticleGPU), (void*)offsetof(ParticleGPU, lifeRatio));
    glVertexAttribDivisor(3, 1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

CParticleSystem::~CParticleSystem()
{
    if (instanceVBO != 0) glDeleteBuffers(1, &instanceVBO);
    if (quadVBO != 0)     glDeleteBuffers(1, &quadVBO);
    if (vao != 0)         glDeleteVertexArrays(1, &vao);
}

GLuint CParticleSystem::LoadTextureArray(const std::vector<std::string>& paths, bool pixelated)
{
    if (paths.empty()) return 0;

    GLuint texArray = 0;
    glGenTextures(1, &texArray);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texArray);

    int width = 0, height = 0, channels = 0;
    stbi_set_flip_vertically_on_load(true);

    for (size_t i = 0; i < paths.size(); ++i)
    {
        unsigned char* data = stbi_load(paths[i].c_str(), &width, &height, &channels, 4);
        if (data)
        {
            if (i == 0)
            {
                glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, width, height,
                    static_cast<GLsizei>(paths.size()), 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            }

            glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, static_cast<GLint>(i),
                width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        }
        else
        {
            std::cerr << "[ERRO CParticleSystem] Falha ao carregar textura: " << paths[i] << std::endl;
        }
    }

    GLint filter = pixelated ? GL_NEAREST : GL_LINEAR;
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
    return texArray;
}

float CParticleSystem::Rand(float minVal, float maxVal)
{
    if (minVal >= maxVal) return minVal;
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(rng);
}

void CParticleSystem::SpawnParticle(const glm::vec3& spawnOrigin)
{
    Particle p;

    float angle = Rand(0.0f, 6.2831853f);
    float radius = config.emitRadius * std::sqrt(Rand(0.0f, 1.0f));
    p.pos = spawnOrigin + glm::vec3(std::cos(angle) * radius, 0.0f, std::sin(angle) * radius);

    p.vel = glm::vec3(
        Rand(config.velMin.x, config.velMax.x),
        Rand(config.velMin.y, config.velMax.y),
        Rand(config.velMin.z, config.velMax.z)
    );

    p.maxLife = Rand(config.lifeMin, config.lifeMax);
    p.life = p.maxLife;
    p.size = config.sizeStart;
    p.color = config.colorStart;

    particles.push_back(p);
}

void CParticleSystem::Burst(const glm::vec3& pos, int count)
{
    for (int i = 0; i < count && particles.size() < MAX_PARTICLES; ++i)
    {
        SpawnParticle(pos);
    }
}

void CParticleSystem::Update(float deltaTime, const glm::vec3& cameraPos)
{
    float dt = std::min(deltaTime, 0.05f);

    spawnAcc += config.rate * dt;
    while (spawnAcc >= 1.0f && particles.size() < MAX_PARTICLES)
    {
        SpawnParticle(config.origin);
        spawnAcc -= 1.0f;
    }

    size_t i = 0;
    while (i < particles.size())
    {
        Particle& p = particles[i];
        p.life -= dt;

        if (p.life <= 0.0f)
        {
            particles[i] = particles.back();
            particles.pop_back();
        }
        else
        {
            p.vel += config.gravity * dt;
            p.pos += p.vel * dt;
            float t = 1.0f - (p.life / p.maxLife);
            p.size = glm::mix(config.sizeStart, config.sizeEnd, t);
            p.color = glm::mix(config.colorStart, config.colorEnd, t);
            ++i;
        }
    }

    if (!config.additive && particles.size() > 1)
    {
        std::sort(particles.begin(), particles.end(), [&cameraPos](const Particle& a, const Particle& b) {
            glm::vec3 da = a.pos - cameraPos;
            glm::vec3 db = b.pos - cameraPos;
            return glm::dot(da, da) > glm::dot(db, db);
            });
    }

    gpuData.clear();
    for (const auto& p : particles)
    {
        float t = 1.0f - (p.life / p.maxLife);
        gpuData.push_back({ glm::vec4(p.pos, p.size), p.color, t });
    }
}

void CParticleSystem::Draw()
{
    if (gpuData.empty()) return;

    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, gpuData.size() * sizeof(ParticleGPU), gpuData.data());

    glEnable(GL_BLEND);
    if (config.additive)
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    else
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(gpuData.size()));
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE);
}