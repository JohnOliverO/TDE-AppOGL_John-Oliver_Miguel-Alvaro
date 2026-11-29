#include "CShadowMap.h"

CShadowMap::CShadowMap()
    : fbo(0), depthTex(0), shadowWidth(2048), shadowHeight(2048)
{
    prevViewport[0] = prevViewport[1] = prevViewport[2] = prevViewport[3] = 0;
}

CShadowMap::~CShadowMap()
{
    if (fbo != 0)
    {
        glDeleteFramebuffers(1, &fbo);
        fbo = 0;
    }

    if (depthTex != 0)
    {
        glDeleteTextures(1, &depthTex);
        depthTex = 0;
    }
}

bool CShadowMap::Init(unsigned int width, unsigned int height)
{
    shadowWidth = width;
    shadowHeight = height;

    // 1. Gerar e vincular a textura de profundidade
    glGenTextures(1, &depthTex);
    glBindTexture(GL_TEXTURE_2D, depthTex);

    // 2. Alocar textura vazia de profundidade (32 bits float)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, shadowWidth, shadowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    // 3. Filtro GL_NEAREST (evita interpolação de profundidade; PCF fará a suavização)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // 4. Wrap GL_CLAMP_TO_BORDER com borda branca (1.0 = profundidade máxima / sem sombra)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // 5. Gerar e vincular o Framebuffer Object (FBO)
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // 6. Anexar a textura de profundidade ao FBO
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTex, 0);

    // 7. Informar ao OpenGL que não haverá renderização de cor neste FBO
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // 8. Verificar integridade do FBO
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "[ERRO CShadowMap] Framebuffer incompleto! Status: 0x"
            << std::hex << status << std::dec << std::endl;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return false;
    }

    // 9. Desvincular o FBO (voltar para a tela padrão)
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

    return true;
}

void CShadowMap::Begin()
{
    // Guarda o viewport atual da janela
    glGetIntegerv(GL_VIEWPORT, prevViewport);

    // Liga o FBO da sombra e ajusta o viewport para a resolução do Shadow Map
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, shadowWidth, shadowHeight);

    // Limpa apenas o buffer de profundidade
    glClear(GL_DEPTH_BUFFER_BIT);
}

void CShadowMap::End()
{
    // Volta ao framebuffer padrão (janela)
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Restaura o viewport original da janela
    glViewport(prevViewport[0], prevViewport[1], prevViewport[2], prevViewport[3]);
}