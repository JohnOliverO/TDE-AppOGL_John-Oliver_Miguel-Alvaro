#pragma once

#include <GL/glew.h>
#include <iostream>

class CShadowMap
{
public:
    CShadowMap();
    ~CShadowMap();

    // Inicializa o FBO e a textura de profundidade
    bool Init(unsigned int width = 2048, unsigned int height = 2048);

    // Prepara o render para o passe de profundidade (Shadow Pass)
    void Begin();

    // Restaura o framebuffer padrão e o viewport original
    void End();

    // Retorna o ID da textura de profundidade para uso nos shaders
    GLuint GetTexture() const { return depthTex; }

    unsigned int GetWidth() const { return shadowWidth; }
    unsigned int GetHeight() const { return shadowHeight; }

private:
    GLuint fbo;
    GLuint depthTex;
    unsigned int shadowWidth;
    unsigned int shadowHeight;

    // Armazena o viewport original antes de alterar para o tamanho da sombra
    GLint prevViewport[4];
};