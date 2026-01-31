#include "shader.h"
#include <ResourceManager.h>
#include <sstream>
#include <iostream>
#include <NoShaderFoundException.h>
#include <CompileShaderFailException.h>
#include <fstream>
#include <CommonInclude.h>
#include <glad.h>

DEFINE_LOG_CATEGORY(LogShader)

void Bwt::Resources::Shader::LoadShaderVertFragShader(const char* vertexShaderFilePath, const char* fragmentShaderFilePath)
{
	ZoneScoped;
	status == Status::Loading;
	try {
		vertexCode = ExtractCode(vertexShaderFilePath);
		fragmentCode = ExtractCode(fragmentShaderFilePath);
		status == Status::CPU_Only;
		ResourceManager::Instance()->PushUploadQueue(this);
	}
	catch (Bwt::Core::Debug::Exception::NoShaderFoundException e)
	{
		std::cerr << e.message << std::endl;
	}
}

void Bwt::Resources::Shader::UploadGPU()
{
	ZoneScoped;
	const char* v = vertexCode.c_str();
	const char* f = fragmentCode.c_str();

	unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
	unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(vertexShader, 1, &v, NULL);
	glShaderSource(fragmentShader, 1, &f, NULL);
	glCompileShader(vertexShader);
	glCompileShader(fragmentShader);

	try {
		Success(vertexShader);
		Success(fragmentShader);
	}
	catch (Bwt::Core::Debug::Exception::CompileShaderFailException e)
	{
		LOG(logError, LogShader, e.message);
	}

	m_shaderProgram = glCreateProgram();

	glAttachShader(m_shaderProgram, vertexShader);
	glAttachShader(m_shaderProgram, fragmentShader);
	glLinkProgram(m_shaderProgram);
	status == Status::Finish;
}

void Bwt::Resources::Shader::UseShader() const
{
	glUseProgram(m_shaderProgram);
}

Bwt::Resources::Shader::~Shader()
{
	glDeleteShader(m_shaderProgram);
}

std::string Bwt::Resources::Shader::ExtractCode(const char* filePath)
{
	std::fstream shaderFile;
	shaderFile.open(filePath);

	if (!shaderFile.is_open())
	{
		shaderFile.close();
		const char* msg = "No Shader was found";
		throw Bwt::Core::Debug::Exception::NoShaderFoundException{ msg };
	}

	std::stringstream shaderStream;
	shaderStream << shaderFile.rdbuf();
	shaderFile.close();

	std::string returnString = shaderStream.str();
	shaderStream.clear();

	return returnString;
}

void Bwt::Resources::Shader::Success(unsigned int shader)
{
	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::stringstream msg;
		msg << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog;
		throw Bwt::Core::Debug::Exception::CompileShaderFailException{ msg.str() };
	}

}

void Bwt::Resources::Shader::SetUniformVector4(const char* name, float v0, float v1, float v2, float v3)
{
	UseShader();
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform4f(location, v0, v1, v2, v3);
}

void Bwt::Resources::Shader::SetUniformVector4(const char* name, Vector4 value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform4f(location, value.x, value.y, value.z, value.w);
}

void Bwt::Resources::Shader::SetUniformColor(const char* name, Color value)
{
	UseShader();
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform4f(location, value.m_r, value.m_g, value.m_b, value.m_a);
}

void Bwt::Resources::Shader::SetUniformVector2(const char* name, Vector2 value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform2f(location, value.x, value.y);
}

void Bwt::Resources::Shader::SetUniformVector3(const char* name, Vector3 value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform3f(location, value.x, value.y, value.z);
}

void Bwt::Resources::Shader::SetUniformFloat(const char* name, float value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform1f(location, value);
}

void Bwt::Resources::Shader::SetUniformInt(const char* name, int value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);
	glUniform1i(location, value);
}

void Bwt::Resources::Shader::SetUniformMatrix3(const char* name, Matrix3 value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);

	glUniformMatrix3fv(location, 1, GL_FALSE, value.ToArray().data());
}

void Bwt::Resources::Shader::SetUniformMatrix4(const char* name, Matrix4 value)
{
	int location = glGetUniformLocation(m_shaderProgram, name);

	glUniformMatrix4fv(location, 1, GL_FALSE, value.ToArray().data());
}
