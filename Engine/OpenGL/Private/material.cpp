#include <material.h>

#include "glad.h"

Bwt::Resources::Material::Material() : color(1.f, 0.5f, 0.31f)
{
}

Bwt::Resources::Material::Material(Bwt::Core::Maths::Vector3 vec)
	: color(1.f, 0.5f, 0.31f)
{
}

Bwt::Core::Maths::Vector3 Bwt::Resources::Material::GetColor() const
{
	return color;
}

void Bwt::Resources::Material::SendDataToShaderPrgram(Shader shader)
{
	shader.SetUniformVector3("material.ambient", ambient);
	shader.SetUniformVector3("material.diffuse", diffuse);
	shader.SetUniformVector3("material.specular", specular);
	shader.SetUniformFloat("material.shininess", Material::shininess);
}
