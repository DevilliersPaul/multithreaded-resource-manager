// OpenGL_Modern.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <shader.h>
#include <application.h>
#include "buffer.h"
#include "Mesh.h"
#include "ResourceManager.h"
#include <Light.h>
#include <glad.h>
#include <scene.h>
#include "pch.h"
#include <ThreadsManager.h>
#include <vector>
#include <string>
#include <future>
#include <tracy/Tracy.hpp>

DEFINE_LOG_CATEGORY(LogTest)

int main(void)
{
	auto begin = std::chrono::high_resolution_clock::now();


	Bwt::Core::Application app{ 1920, 1080, "Scene Modern OpenGL" };
	Bwt::Resources::Shader s{ "Assets/Shaders/Shader.vert", "Assets/Shaders/Shader.frag" };
	app.AddShaderProgram(&s);

	Bwt::Core::ThreadPool threadPool (10);

	std::vector<std::string> objPaths = {
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj",
		"Assets/Obj/indoorplant_02.obj"
	};

	std::vector<Mesh> meshes(objPaths.size());
	std::vector<std::future<bool>> results;

	results.reserve(objPaths.size());

	for (size_t i = 0; i < objPaths.size(); ++i)
	{
		results.push_back(threadPool.EnqueueTask(&Mesh::LoadFromOBJ, &meshes[i], objPaths[i].c_str()));
	}


	Bwt::Resources::ResourceManager resourcemanager;

	glEnable(GL_CULL_FACE);
	glCullFace(GL_FRONT);
	glFrontFace(GL_CW);
	glEnable(GL_DEPTH_TEST);

	float vertices[] = {
	    -1, 0, -1, 1.f, 0.f, 0.f,
	    1, 0, -1, 0.f, 1.f, 0.f,
	    1, 0, 1, 0.f, 0.f, 1.f,
	    -1, 0, 1, 1.f, 1.f, 0.f,
	    0, 2, 0, 0.f, 1.f, 1.f};
	unsigned int indices[] = {
	    0, 4, 1, 1, 4, 2, 2, 4, 3, 3, 4, 0,
	    3, 0, 2, 2, 0, 1};


	for (size_t i = 0; i < results.size(); ++i)
	{
		if (results[i].get())
		{
			meshes[i].CreateBufferForShader();
		}
	}


	//// Texture
	std::string                   name        = "TestTexture";
	std::filesystem::path         pathTexture = "Assets/2017-12-10_Feui1le_939863029570723844_DQsQYsIVAAAE6a4.jpg";
	Bwt::Resources::TextureParams params;
	params.wrapMode = GL_CLAMP_TO_EDGE;

	//// Create texture
	Bwt::Resources::Texture *texture = resourcemanager.CreateTexture<Bwt::Resources::Texture>(name, pathTexture, params);

	// Bind
	texture->Bind(0);
	s.SetUniformInt("gSampler", 0);

	for (size_t i = 0; i < meshes.size(); ++i)
	{
		meshes[i].pTexture = texture;
	}


	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (3 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *) (6 * sizeof(float)));
	// End texture
	
	std::vector<Model> models;
	models.reserve(meshes.size());

	for (size_t i = 0; i < meshes.size(); ++i)
	{
		Vector3 position = { 0.f, 0.f, 0.f };
		Vector3 scale = { 1.f + (float)i * 4.f, 1.f + (float)i * 4.f, 1.f + (float)i * 4.f };//seulement change scale et pas pos sinon :(

		models.emplace_back(position, &meshes[i], scale);
	}

	PointLight light{};
	light.position   = {1.5f, 2.0f, 0.f};
	light.colorLight = {1.f, 1.f, 1.f};
	light.ambient    = {0.2f, 0.f, 0.2f};
	light.diffuse    = {0.5f, 0.5f, 0.5f};
	light.specular   = {1.0f, 1.0f, 1.0f};

	
	Scene myScene{};
	for (size_t i = 0; i < models.size(); ++i)
	{
		myScene.Add(&models[i]);
	}
	myScene.AddLight(light);


	app.Run(&myScene);
	threadPool.ShutDown();

	auto end = std::chrono::high_resolution_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);

	std::cout << "Run time : " << elapsed.count() << " milliseconds" << std::endl;
	return 0;
}