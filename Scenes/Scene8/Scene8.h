#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"
#include "Engine/CAsset.h"
#include "Engine/CSkybox.h"
#include "Engine/CPrimitives.h"
#include "Engine/CShadowMap.h"
#include "Engine/CScreenQuad.h"
#include "Engine/CParticleSystem.h"



class Scene8 : public CSceneBase
{
public:
		Scene8();
		~Scene8();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		void ShowGUI();

private:

	// Desenha os objetos que lançam sombras
	void DrawCasters(const std::string& shaderName, bool isDepthPass = false);

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;			

	// Texto
	CText* pText;

	// Shadow Map
	CShadowMap* pShadowMap;

	// Terreno
	CAsset* pTerrain;
    CAsset* pTerrainDynamic = nullptr;
    // NM48 toggle starts disabled so the first N enables the comparison.
    bool m_bFurnaceNormal = false;
    CSkybox* pSkybox = nullptr;

	// Caixas
	CAsset* pWater;

	// Cubo
	CAsset* pCube;

	// Piramide
	CAsset* pFireMesh;

	// Casa
	CAsset* pObjects;

	// Quantidade de reflexão ambiente dos objetos
	float ambientStrength;

	// Ativa a GUI
	bool bActiveGUI;

	// Posição da fonte de luz
	glm::vec3 lightPos;

	// Lâmpada
	CPrimitives pLamp;
	float fSpeed;

	// Brilho do reflexo especular
	float Shininess;

	// Cor da luz
	glm::vec3 LightColor;

	// Cor do asset
	glm::vec4 assetColor;

	// Casa
	CAsset* pVegetation;

	// Fog parameters
	glm::vec4 FogColor;
	float FogDensity;
	int FogMode;
	float FogStart;
	float FogEnd;
	bool FogEnable;

	/////////////////////////////
	// Parâmetros do Shadow Map//
	/////////////////////////////
	// Matriz de espaço da luz (light space matrix) é usada para projetar as sombras no espaço da luz
	CShadowMap m_shadowMap; // Gerenciador do Shadow Map
	glm::mat4 m_lightSpace; // Matriz de espaço da luz (light space matrix)

	// Parâmetros da luz
	float m_lightFOV; // Campo de visão da luz
	float m_lightNear; // Distância próxima da luz
	float m_lightFar; // Distância distante da luz
	glm::vec3 m_lightTarget; // Para onde a luz está apontando (centro da cena)

	// Shadow parameters
	bool m_bShadows = false; // Ativa/desativa sombras
	float m_biasMin = 0.00005f; // Evita shadow acne (artefatos de sombra)
	float m_biasMax = 0.0005f; // Evita shadow acne (artefatos de sombra)

	// Debug depth map
	bool m_bDebugDepth = false;
	CScreenQuad* pScreenQuad = nullptr; // Quad para renderizar o depth map na tela

	///////////////////////////
	// Sistema de Partículas //
	///////////////////////////
	CParticleSystem* pFire = nullptr;
	CParticleSystem* pSmoke = nullptr;
	GLuint m_smokeTexArray = 0;
	glm::vec3 firePos = glm::vec3(0.0f, 0.0f, 0.0f);
	bool bParticles = true;
};

