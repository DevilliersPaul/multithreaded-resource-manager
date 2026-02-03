//OpenGL_Modern.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.


#include "pch.h"

using namespace Bwt;
using namespace Bwt::Resources;
using namespace Bwt::Core;

DEFINE_LOG_CATEGORY(LogTest)

int main(void)
{
	//LogTest.Enabled = false;
	//THREAD.Enabled = false;
	//LogMesh.Enabled = false;
	auto begin = std::chrono::high_resolution_clock::now();

	
	Bwt::Core::Application app{ 1920, 1080, "Scene Modern OpenGL" };
	bool restart = true;
	while (restart)
	{
		system("cls");
		if (app.multithread) 
		{
			std::cout << "24 thread" << std::endl;
			ResourceManager::Instance()->Init(24);
		}
		else
		{
			std::cout << "1 thread" << std::endl;
			ResourceManager::Instance()->Init(1);
		}
		

		std::vector<std::string> objPaths = {
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj",
			"Assets/Obj/indoorplant_02.obj"
		};

		std::vector<std::string> texturePaths = {
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg",
			"Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg"
		};

		glEnable(GL_CULL_FACE);
		glCullFace(GL_FRONT);
		glFrontFace(GL_CW);
		glEnable(GL_DEPTH_TEST);

		//// Create texture
		for (int i = 0; i < texturePaths.size(); i++)
		{
			ResourceManager::CreateTexture("Texture", texturePaths[i]);
		}

		for (int i = 0; i < objPaths.size(); i++)
		{
			ResourceManager::CreateMesh("Mesh", objPaths[i]);
		}
		ResourceManager::CreateShader("defaultShader", "Assets/Shaders/Shader.frag", "Assets/Shaders/Shader.vert");

		Texture* texture = ResourceManager::Get<Bwt::Resources::Texture>("Texture");
		Shader* shader = ResourceManager::Get<Bwt::Resources::Shader>("defaultShader");
		Mesh* mesh = ResourceManager::Get<Bwt::Resources::Mesh>("Mesh");
		app.AddShaderProgram(shader);

		texture->Bind(0);
		shader->SetUniformInt("gSampler", 0);

		mesh->pTexture = texture;

		Model model({ 0.f, 0.f, 0.f }, mesh, { 1.f, 1.f, 1.f });

		PointLight light{};
		light.position = { 1.5f, 2.0f, 0.f };
		light.colorLight = { 1.f, 1.f, 1.f };
		light.ambient = { 0.2f, 0.f, 0.2f };
		light.diffuse = { 0.5f, 0.5f, 0.5f };
		light.specular = { 1.0f, 1.0f, 1.0f };


		Scene myScene{};
		myScene.AddLight(light);
		myScene.Add(&model);

		restart = app.Run(&myScene);

		ResourceManager::Clear();
		app.AddShaderProgram(nullptr);
		auto end = std::chrono::high_resolution_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

		std::cout << "Run time : " << elapsed.count() << " milliseconds" << std::endl;
		
	}
	return 0;
}
