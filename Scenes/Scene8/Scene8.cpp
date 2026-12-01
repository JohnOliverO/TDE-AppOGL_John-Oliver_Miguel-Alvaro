#include "Scene8.h"


Scene8::Scene8()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 3.0f, 10.0f));
	pCamera->MovementSpeed = 100.0f;

	// Cria o Timer
	pTimer = NULL;
	pTimer = new CTimer();
	pTimer->Init();

	// Cria gerenciador de impressão de texto na tela
	pText = NULL;
	pText = new CText();
	pText->InitTextManager();

	// Cria o gerenciador de Shadow Map
	pShadowMap = NULL;
	pShadowMap = new CShadowMap();
	pShadowMap->Init(2048, 2048);

	// Cria o gerenciador de quad para renderizar o depth map na tela
	pScreenQuad = NULL;
	pScreenQuad = new CScreenQuad();

	// Cria os shaders
	pShader = NULL;
	pShader = new CShader();
	// Carrega os shaders comuns (sem luz, sem neblina, sem sombras)
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");

	// Carrega os shaders comuns feitos em aula (com luz, neblina e sombras)
	pShader->LoadShader("Skybox", "Scenes/Common/Skybox.vert", "Scenes/Common/Skybox.frag");
	pShader->LoadShader("Asset", "Scenes/Common/Assets.vert", "Scenes/Common/Assets.frag");
	pShader->LoadShader("Light", "Scenes/Common/Light.vert", "Scenes/Common/Light.frag");
	pShader->LoadShader("Blend", "Scenes/Common/Blend.vert", "Scenes/Common/Blend.frag");
	pShader->LoadShader("Fog", "Scenes/Common/Fog.vert", "Scenes/Common/Fog.frag");
	pShader->LoadShader("ColorLightFog", "Scenes/Common/ColorLightFog.vert", "Scenes/Common/ColorLightFog.frag");

	pShader->LoadShader("Primitives", "Scenes/Common/Primitives.vert", "Scenes/Common/Primitives.frag");

	// Carrega os shaders feitos para o TDE (com luz, neblina e sombras)
	pShader->LoadShader("ShadowDepth", "Scenes/Common/ShadowDepth.vert", "Scenes/Common/ShadowDepth.frag");
	pShader->LoadShader("ColorLightFogShadow", "Scenes/Common/ColorLightFogShadow.vert", "Scenes/Common/ColorLightFogShadow.frag");
	pShader->LoadShader("DebugDepth", "Scenes/Common/DebugDepth.vert", "Scenes/Common/DebugDepth.frag");

	pShader->LoadShader("Particles", "Scenes/Common/Particles.vert", "Scenes/Common/Particles.frag");

	// Carrega os 12 PNGs da fumaça do Minecraft (ajuste o caminho conforme sua pasta)
	std::vector<std::string> smokePaths = {
		"Scenes/Textures/big_smoke_0.png",
		"Scenes/Textures/big_smoke_1.png",
		"Scenes/Textures/big_smoke_2.png",
		"Scenes/Textures/big_smoke_3.png",
		"Scenes/Textures/big_smoke_4.png",
		"Scenes/Textures/big_smoke_5.png",
		"Scenes/Textures/big_smoke_6.png",
		"Scenes/Textures/big_smoke_7.png",
		"Scenes/Textures/big_smoke_8.png",
		"Scenes/Textures/big_smoke_9.png",
		"Scenes/Textures/big_smoke_10.png",
		"Scenes/Textures/big_smoke_11.png"
	};
	m_smokeTexArray = CParticleSystem::LoadTextureArray(smokePaths, true); // true = pixelado estilo Minecraft

	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	//pTextures = new CTextures();
	
	pTerrain = NULL;
	pTerrain = new CAsset("Scenes/Scene8/Terrain.obj");

	pBoxes = NULL;
	pBoxes = new CAsset("Scenes/Scene8/Boxes.obj");

	pCube = NULL;
	pCube = new CAsset("Scenes/Scene8/Cube.obj");

	pPyramid = NULL; 
	pPyramid = new CAsset("Scenes/Scene8/Pyramid.obj");

	pHouse = NULL;
	pHouse = new CAsset("Scenes/Scene8/casa.obj");

	pGrass1 = NULL;
	pGrass1 = new CAsset("Scenes/Scene8/Grama1.obj");

	ambientStrength = 0.1f;

	// Inicia com a GUI desativada
	bool bActiveGUI = false;

	// Posição da fonte de luz (Point Light)
	lightPos = glm::vec3(0.0f, 10.0f, 20.0f);

	// Cria lâmpada (apenas para observação)
	pLamp.generateSphere(0.3f);
	pLamp.setupBuffers();

	// Velocidade de deslocamento da lâmpada
	fSpeed = 10.0f;

	// Intensidade do reflexo especular
	Shininess = 32.0f;

	// Cor da luz
	LightColor = glm::vec3(1.0, 1.0, 1.0);

	// Cor do assert
	assetColor = glm::vec4(1.0, 1.0, 1.0, 1.0);

	FogColor = glm::vec4(0.5, 0.5, 0.5, 1.0);
	FogDensity = 0.03;
	FogMode = 0;
	FogStart = 0.0;
	FogEnd = 100.0;
	FogEnable = true;

	/////////////////////////////
	// Parâmetros do Shadow Map//
	/////////////////////////////
	m_lightFOV = 100.0f;
	m_lightNear = 1.0f;
	m_lightFar = 150.0f;

	m_lightTarget = glm::vec3(0.0f, 0.0f, 0.0f); // Centro da cena

}

Scene8::~Scene8()
{
	//Destroi Lâmpada
	pLamp.cleanup();

	if (pGrass1) {
		delete pGrass1;
		pGrass1 = NULL;
	}

	if (pHouse) {
		delete pHouse;
		pHouse = NULL;
	}

	if (pTerrain) {
		delete pTerrain;
		pTerrain = NULL;
	}

	if (pBoxes) {
		delete pBoxes;
		pBoxes = NULL;
	}

	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}

	if (pShader)
	{
		delete pShader;
		pShader = NULL;
	}

	if (pGridAxis)
	{
		delete pGridAxis;
		pGridAxis = NULL;
	}

	if (pTextures)
	{
		delete pTextures;
		pTextures = NULL;
	}

	if (pTimer)
	{
		delete pTimer;
		pTimer = NULL;
	}

	if (pText)
	{
		delete pText;
		pText = NULL;
	}

	if (pShadowMap)
	{
		delete pShadowMap;
		pShadowMap = NULL;
	}

	if (pScreenQuad)
	{
		delete pScreenQuad;
		pScreenQuad = NULL;
	}

	if (pCube)
	{
		delete pCube;
		pCube = NULL;
	}

	if (pPyramid)
	{
		delete pPyramid;
		pPyramid = NULL;
	}


}

void Scene8::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	glm::vec4 clearColor = FogEnable ? FogColor : glm::vec4(0.1f, 0.1f, 0.15f, 1.0f);

	// 1. Cálculo da matriz da luz (recalculada todo frame)
	glm::vec3 diff = m_lightTarget - lightPos; // Vetor da luz para o alvo
	glm::vec3 dir = (glm::length(diff) > 0.001f) ? glm::normalize(diff) : glm::vec3(0.0f, -1.0f, 0.0f); // Normaliza o vetor da luz para o alvo (evita divisão por zero)
	glm::vec3 up = (fabs(dir.y) > 0.99f) ? glm::vec3(0.0f, 0.0f, -1.0f) : glm::vec3(0.0f, 1.0f, 0.0f); // Define o vetor up da luz (evita singularidade quando a luz está apontando para cima ou para baixo)

	glm::mat4 lightView = glm::lookAt(lightPos, m_lightTarget, up); // Calcula a matriz de visualização da luz
	glm::mat4 lightProj = glm::perspective(glm::radians(m_lightFOV), 1.0f, m_lightNear, m_lightFar); // Calcula a matriz de projeção da luz (perspectiva)

	m_lightSpace = lightProj * lightView; // Calcula a matriz de espaço da luz (light space matrix) que será usada para projetar as sombras

	// =================================
	// Mapa de Profundidade (Shadow Map)
	// =================================
	pShadowMap->Begin(); // Liga FBO, muda viewport para 2048x2048 e limpa GL_DEPTH_BUFFER_BIT

	glDisable(GL_CULL_FACE); // Evita que superfícies abertas (terreno) sumam
	glEnable(GL_POLYGON_OFFSET_FILL); // Evita shadow acne (artefatos de sombra)
	glPolygonOffset(2.0f, 4.0f); // Reduz shadow acne

	pShader->Use("ShadowDepth");
	pShader->SetMat4("lightSpaceMatrix", m_lightSpace);

	// Desenha apenas os objetos que projetam sombra (sem lâmpada e sem grama)
	DrawCasters("ShadowDepth", true);

	glDisable(GL_POLYGON_OFFSET_FILL);
	glEnable(GL_CULL_FACE);

	pShadowMap->End(); // Restaura FBO 0 e o viewport original da janela

	// Clear the color and depth buffers
	glClearColor(clearColor.r , clearColor.g , clearColor.b , clearColor.a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Create transformations 
	// Note: In a real application, you would typically calculate the projection and view matrices 
	// once per frame and pass them to your shaders
	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/* Draw the 3D grid
	pShader->Use("Grid");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pShader->SetFloat("uGridSpacing", 1.0f);
	pShader->SetFloat("uFadeStart", 18.f);
	pShader->SetFloat("uFadeEnd", 100.f);
	pShader->SetVec3("uCamPos", pCamera->Position);
	pGridAxis->DrawGrid();
	// Draw the 3D axis
	pShader->Use("Axis");
	pShader->SetMat4("uProj", projection);
	pShader->SetMat4("uView", view);
	pGridAxis->DrawAxis();
	*/
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Desenha a cena
	// Desenha a lâmpada
	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	model = glm::mat4(1.0f);
	model = glm::translate(model, lightPos);
	pShader->SetMat4("model", model);

	pLamp.render();

	// Objetos com interação com Neblina

	// Escolha dinâmica do shader (com ou sem sombra)
	std::string litShader = m_bShadows ? "ColorLightFogShadow" : "ColorLightFog";

	pShader->Use(litShader);
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	pShader->SetVec4("FogColor", FogColor);
	pShader->SetFloat("FogDensity", FogDensity);
	pShader->SetInt("FogMode", FogMode);
	pShader->SetFloat("FogStart", FogStart);
	pShader->SetFloat("FogEnd", FogEnd);
	pShader->SetVec3("CameraPos", pCamera->Position);
	pShader->SetBool("FogEnable", FogEnable);

	pShader->SetFloat("AmbientStrength", ambientStrength);
	pShader->SetVec3("LightPos", lightPos);
	pShader->SetVec3("ViewPos", pCamera->Position);
	pShader->SetVec3("LightColor", LightColor);
	pShader->SetFloat("Shininess", Shininess);

	// Envia os dados da sombra apenas quando o shader com sombra estiver ativo
	if (m_bShadows)
	{
		pShader->SetMat4("lightSpaceMatrix", m_lightSpace);
		pShader->SetFloat("uBiasMin", m_biasMin);
		pShader->SetFloat("uBiasMax", m_biasMax);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, pShadowMap->GetTexture());
		pShader->SetInt("uShadowMap", 5);
		glActiveTexture(GL_TEXTURE0);
	}
	
	// Desenha os objetos opacos que projetam sombra (terreno, casa, cubo e caixas)
	DrawCasters(litShader, false);

	/*
	std::string shaderToUse = FogEnable ? "Fog" : "Light";

	if (FogEnable == true)
	{
		// Objetos com interação com Neblina
		pShader->Use("Fog");
		pShader->SetMat4("projection", projection);
		pShader->SetMat4("view", view);

		pShader->SetVec4("FogColor", FogColor);
		pShader->SetFloat("FogDensity", FogDensity);
		pShader->SetInt("FogMode", FogMode);
		pShader->SetFloat("FogStart", FogStart);
		pShader->SetFloat("FogEnd", FogEnd);
		pShader->SetVec3("CameraPos", pCamera->Position);
		pShader->SetBool("FogEnable", FogEnable);
	}
	else
	{
		// Objetos com interação com luz
		pShader->Use("Light");
		pShader->SetMat4("projection", projection);
		pShader->SetMat4("view", view);

		pShader->SetFloat("AmbientStrength", ambientStrength);
		pShader->SetVec3("LightPos", lightPos);
		pShader->SetVec3("ViewPos", pCamera->Position);
		pShader->SetVec3("LightColor", LightColor);
		pShader->SetFloat("Shininess", Shininess);
	}
	*/

	/////////////////////////////////////////////////////
	//////////////// TRANSPARÊNCIA //////////////////////
	/////////////////////////////////////////////////////

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glDisable(GL_CULL_FACE);

	// Desenha a piramide
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(5.0f, 0.0f, 5.0f));
	pShader->SetMat4("model", model);
	pPyramid->Draw(pShader->GetProgram(litShader));

	// Desenha a grama
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, -5.0f));
	pShader->SetMat4("model", model);
	pGrass1->Draw(pShader->GetProgram(litShader));

	glDisable(GL_BLEND);

	glEnable(GL_CULL_FACE);
	/*
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glDisable(GL_CULL_FACE);

	// Objetos sem interação com luz
	pShader->Use("Blend");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	// Passa a cor do asset + canal alpha
	pShader->SetVec4("assetColor", assetColor);

	// Desenha a piramide
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(-10.0f, 0.0f, 0.0f));
	pShader->SetMat4("model", model);
	pPyramid->Draw(pShader->GetProgram("Blend"));

	// Desenha a grama
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
	pShader->SetMat4("model", model);
	pGrass1->Draw(pShader->GetProgram("Blend"));

	glDisable(GL_BLEND);

	glEnable(GL_CULL_FACE);
	*/
	// ==========================================
	// DEBUG: Mapa de Profundidade no canto superior direito
	// ==========================================
	if (m_bDebugDepth && pScreenQuad != nullptr)
	{
		// Guarda o viewport atual da janela
		GLint vp[4];
		glGetIntegerv(GL_VIEWPORT, vp);

		// Define um quadrado de 256x256 no canto superior direito
		int debugSize = 256;
		glViewport(vp[2] - debugSize - 10, vp[3] - debugSize - 10, debugSize, debugSize);

		glDisable(GL_DEPTH_TEST);

		pShader->Use("DebugDepth");
		pShader->SetFloat("nearP", m_lightNear);
		pShader->SetFloat("farP", m_lightFar);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, pShadowMap->GetTexture());
		pShader->SetInt("uDepthMap", 0);

		pScreenQuad->RenderScreenQuad();

		glBindTexture(GL_TEXTURE_2D, 0);
		glEnable(GL_DEPTH_TEST);

		// Restaura o viewport original da tela inteira
		glViewport(vp[0], vp[1], vp[2], vp[3]);
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (FIM)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw text on the screen (disable depth test and use orthographic projection)
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 100.0f, 0.3f);
	pText->RenderText(std::format("CamFoward\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Front.x, pCamera->Front.y, pCamera->Front.z), 5.0f, 80.0f, 0.3f);

	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}

void Scene8::DrawCasters(const std::string& shaderName, bool isDepthPass)
{
	glm::mat4 model;

	// 1. Terreno
	model = glm::mat4(1.0f);
	pShader->SetMat4("model", model);
	isDepthPass ? pTerrain->DrawDepth() : pTerrain->Draw(pShader->GetProgram(shaderName));

	// 2. Casa 
	model = glm::translate(glm::mat4(1.0f), glm::vec3(-16.0f, 0.0f, 0.0f));
	pShader->SetMat4("model", model);
	isDepthPass ? pHouse->DrawDepth() : pHouse->Draw(pShader->GetProgram(shaderName));

	
	// 3. Cubo
	model = glm::translate(glm::mat4(1.0f), glm::vec3(20.0f, 0.0f, 0.0f));
	pShader->SetMat4("model", model);
	isDepthPass ? pCube->DrawDepth() : pCube->Draw(pShader->GetProgram(shaderName));

	// 4. Caixas
	model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	pShader->SetMat4("model", model);
	isDepthPass ? pBoxes->DrawDepth() : pBoxes->Draw(pShader->GetProgram(shaderName));
}


void Scene8::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	if (input.IsKeyJustPressed(GLFW_KEY_ENTER))
	{
		bActiveGUI = !bActiveGUI;
		input.SetCursorMode(bActiveGUI ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);

		std::cout << "GUI mode: '" << bActiveGUI << "'" << std::endl;
	}

	if (bActiveGUI == false)
	{
		// Camera movement
		if (input.IsKeyPressed(GLFW_KEY_W))
			pCamera->ProcessKeyboard(FORWARD, deltaTime);
		if (input.IsKeyPressed(GLFW_KEY_S))
			pCamera->ProcessKeyboard(BACKWARD, deltaTime);
		if (input.IsKeyPressed(GLFW_KEY_A))
			pCamera->ProcessKeyboard(LEFT, deltaTime);
		if (input.IsKeyPressed(GLFW_KEY_D))
			pCamera->ProcessKeyboard(RIGHT, deltaTime);
		if (input.IsKeyPressed(GLFW_KEY_E))
			pCamera->ProcessKeyboard(UP, deltaTime);
		if (input.IsKeyPressed(GLFW_KEY_Q))
			pCamera->ProcessKeyboard(DOWN, deltaTime);

		// Teclas de controle interativo de posição da luz
		if (input.IsKeyPressed(GLFW_KEY_UP))
			lightPos.z -= fSpeed * deltaTime;
		if (input.IsKeyPressed(GLFW_KEY_DOWN))
			lightPos.z += fSpeed * deltaTime;
		if (input.IsKeyPressed(GLFW_KEY_LEFT))
			lightPos.x -= fSpeed * deltaTime;
		if (input.IsKeyPressed(GLFW_KEY_RIGHT))
			lightPos.x += fSpeed * deltaTime;
		if (input.IsKeyPressed(GLFW_KEY_PAGE_DOWN))
			lightPos.y -= fSpeed * deltaTime;
		if (input.IsKeyPressed(GLFW_KEY_PAGE_UP))
			lightPos.y += fSpeed * deltaTime;

		// Toggle shadows on/off
		if (input.IsKeyJustPressed(GLFW_KEY_J))
			m_bShadows = !m_bShadows;

		// Toggle debug depth map on/off
		if (input.IsKeyJustPressed(GLFW_KEY_K))
			m_bDebugDepth = !m_bDebugDepth;

		// Increase/decrease movement speed
		if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
			pCamera->MovementSpeed = SPEED_MULTIPLIER;
		else
			pCamera->MovementSpeed = SPEED;

		// Process mouse movement
		glm::vec2 mouseDelta = input.GetMouseDelta();
		if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
		{
			pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
		}

		// Process scroll
		float scrollOffset = input.GetScrollOffset();
		if (scrollOffset != 0.0f)
		{
			pCamera->ProcessMouseScroll(scrollOffset);
		}
	}
	else
	{
		ShowGUI(); // Show Graphics User Interface
	}
}

void Scene8::ShowGUI()
{
	ImGuiColorEditFlags flags = ImGuiColorEditFlags_Float;

	ImGui::Begin("Light Options:");

	ImGui::SliderFloat("Ambient Strenght", &ambientStrength, 0.0f, 1.0f, "%.2f");
	ImGui::SliderFloat("Shininess", &Shininess, 0.1f, 254.0f, "%.2f");
	ImGui::ColorEdit4("Light Color", (float*)&LightColor, flags);
	ImGui::NewLine();
	ImGui::ColorEdit4("Asset Color", (float*)&assetColor, flags);

	if (ImGui::CollapsingHeader("Shadow Map"))
	{
		ImGui::Checkbox("Ativar Sombras", &m_bShadows);
		ImGui::DragFloat3("Alvo da Luz", &m_lightTarget.x, 0.5f, -100.0f, 100.0f);
		ImGui::SliderFloat("Light FOV", &m_lightFOV, 30.0f, 160.0f);
		ImGui::SliderFloat("Light Near", &m_lightNear, 0.1f, 20.0f);
		ImGui::SliderFloat("Light Far", &m_lightFar, 50.0f, 300.0f);
		ImGui::SliderFloat("Bias Min", &m_biasMin, 0.00001f, 0.01f, "%.5f");
		ImGui::SliderFloat("Bias Max", &m_biasMax, 0.0001f, 0.05f, "%.4f");

		ImGui::Checkbox("Mostrar Mapa de Profundidade (Debug)", &m_bDebugDepth);
	}
	ImGui::End();

	ImGui::Begin("Fog Options:");
	ImGui::Text("Fog Mode:");
	ImGui::RadioButton("Linear", &FogMode, 0); ImGui::SameLine();
	ImGui::RadioButton("Exponential", &FogMode, 1); ImGui::SameLine();
	ImGui::RadioButton("Quadratic", &FogMode, 2); ImGui::SameLine();
	ImGui::ColorEdit4("Fog Color", (float*)&FogColor, flags);
	ImGui::SliderFloat("Fog Density", &FogDensity, 0.0f, 1.0f, "%.2f");
	ImGui::SliderFloat("Fog Start", &FogStart, 0.0f, 1000.0f, "%.2f");
	ImGui::SliderFloat("Fog End", &FogEnd, 0.0f, 1000.0f, "%.2f");
	ImGui::Checkbox("Fog Enable", &FogEnable);
	ImGui::End();
}