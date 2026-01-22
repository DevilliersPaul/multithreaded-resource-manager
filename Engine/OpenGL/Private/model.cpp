#include "model.h"
#include <shader.h>
#include <glad.h>
#include <camera.h>



Bwt::LowRenderer::Model::Model(const Bwt::Core::Maths::Vector3& position)
	: transform(position), mesh(nullptr), mat({ 1.f, 1.f, 0.f })
{
}
Bwt::LowRenderer::Model::Model(const Bwt::Core::Maths::Vector3& position, Mesh* _mesh)
	: transform(position), mesh(_mesh), mat({ 1.f, 1.f, 0.f })
{
	transform.scale = { 1.f, 1.f, 1.f };
}

Bwt::LowRenderer::Model::~Model()
{
	mesh->~Mesh();
}

void Bwt::LowRenderer::Model::RenderMesh(Bwt::Resources::Shader* shaderProgram, Bwt::LowRenderer::Camera* camera, float angle)
{
	if (camera == nullptr)
		return;

	Matrix4 model = transform.GetTransformMatrix();
	float dis = 10.f;

	Matrix4 vp = camera->GetVPMatrix(false);
	Matrix4 mvp = vp * model;

	shaderProgram->SetUniformVector3("objectColor", mat.GetColor());
	shaderProgram->SetUniformMatrix4("mvp", mvp.Transpose());
	shaderProgram->SetUniformMatrix4("model", model.Transpose());
	shaderProgram->UseShader();

	mesh->Draw();
}

void Bwt::LowRenderer::Model::SetMesh(Mesh* mesh)
{
	Model::mesh = mesh;
}
