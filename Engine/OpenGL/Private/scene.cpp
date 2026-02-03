#include "scene.h"


Bwt::Resources::Scene::~Scene()
{
	for (int i = 0; i < meshes.size(); i++)
		meshes[i]->~Model();
}

std::vector<Model*> Bwt::Resources::Scene::GetMeshes()
{
	return meshes;
}

void Bwt::Resources::Scene::Add(Model* model)
{
	meshes.push_back(model);
}

void Bwt::Resources::Scene::AddLight(PointLight light)
{
	lightManager.AddPointLight(light);
}

void Bwt::Resources::Scene::renderScene(Shader* shaderProgram, Bwt::LowRenderer::Camera* camera, float angle)
{
	if (lightManager.GetPointLights().size() >= 1)
	{
		PointLight p = lightManager.GetPointLights().at(0);
		shaderProgram->UseShader();
		p.SendDataToShader(shaderProgram);

		shaderProgram->SetUniformVector3("lightColor", p.colorLight);

		shaderProgram->SetUniformVector3("lightPosition", p.position);

		shaderProgram->SetUniformVector3("viewPos", camera->transform.position);

	}

	for (int i = 0; i < meshes.size(); i++)
		meshes[i]->RenderMesh(shaderProgram, camera, angle);
}
