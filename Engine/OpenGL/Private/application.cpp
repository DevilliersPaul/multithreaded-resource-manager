#include "application.h"

#include <exception>
#include <iostream>
#include <cstdlib>

#include <WindowCreationFailException.h>
#include <GladInitializeFailException.h>

#include <math.h>
#include <Matrix4.h>
#include <camera.h>
#include <buffer.h>
#include <tracy/Tracy.hpp>
#include <glad.h>
#include <ResourceManager.h>

Bwt::LowRenderer::Camera Bwt::Core::Application::camera = { {0.f, 0.f, 3.f}, 
Matrix4::GetPerspectiveMatrix(1980.f, 1080.f, 0.001f, 100.f, 90.f) };
bool Bwt::Core::Application::multithread = false;

Bwt::Core::Application::Application(int width, int height, const char* title)
{
	if (!glfwInit())
		throw std::exception("Can't initialize glfw library !");

	window = glfwCreateWindow(width, height, title, NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		throw Bwt::Core::Debug::Exception::WindowCreationFailException("Creation of window failed");
	}
	
	glfwMakeContextCurrent(window);

	glfwSetKeyCallback(window, key_callback);
	glfwSetScrollCallback(window, scroll_callback);
	glfwSetWindowUserPointer(window, this);

	try {
		InitializeGladLibrary();
	}
	catch (Bwt::Core::Debug::Exception::GladInitializeFailException e)
	{
		std::cerr << e.message << std::endl;
	}
}

Bwt::Core::Application::~Application()
{
	glfwTerminate();
}

void Bwt::Core::Application::SetBackGroundColor(Color color)
{
	bg = color;
}

void Bwt::Core::Application::SetBackGroundColor(float r, float g, float b, float a)
{
	bg = Color{ r, g, b, a };
}

void Bwt::Core::Application::AddShaderProgram(Bwt::Resources::Shader* shader)
{
	shaderProgram = shader;
}

void Bwt::Core::Application::RemoveShaderProgram(Bwt::Resources::Shader* shader)
{
	shaderProgram = nullptr;
}
void Bwt::Core::Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_W && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Move(camera.transform.forward * camera.speed);
		std::cout << camera.transform.position << std::endl;
	}

	if (key == GLFW_KEY_S && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Move(camera.transform.forward.GetOpposed() * camera.speed);
		std::cout << camera.transform.position << std::endl;
	}

	if (key == GLFW_KEY_D && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Move(camera.transform.right * camera.speed);
		std::cout << camera.transform.position << std::endl;
	}

	if (key == GLFW_KEY_A && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Move(camera.transform.right.GetOpposed() * camera.speed);
		std::cout << camera.transform.position << std::endl;
	}

	if (key == GLFW_KEY_Q && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Rotate({ 0.f, camera.speedRotation, 0.f });
	}

	if (key == GLFW_KEY_E && (action == GLFW_REPEAT || action == GLFW_PRESS))
	{
		camera.Rotate({ 0.f, -camera.speedRotation, 0.f });
	}
	if (key == GLFW_KEY_ESCAPE && (action == GLFW_PRESS)) 
	{
		std::exit(0);
	}
	if (key == GLFW_KEY_T && (action == GLFW_PRESS))
	{
		multithread = !multithread;
	}
	if (key == GLFW_KEY_R && (action == GLFW_PRESS))
	{
		Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
		app->RequestRestart();
	}


}

void Bwt::Core::Application::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	if (yoffset != 0)
	{
		camera.Move(camera.transform.up * yoffset * camera.speed);
	}
}

bool Bwt::Core::Application::Run(Scene* scene)
{
	float angle = 0.f;
	m_restartRequested = false;
	while (!glfwWindowShouldClose(window) && !m_restartRequested)
	{
		ResourceManager::UploadRessource();
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		using namespace Bwt::Core::Maths;

		Matrix4 model = Matrix4::CreateTransformMatrix({ 0.f, 0.f, 0.f }, { 0.f, angle * (PI/180), 0.f}, {1.f, 1.f, 1.f});
		
		scene->renderScene(shaderProgram, &camera, angle);
		glfwSwapBuffers(window);
		glfwPollEvents();

		angle+= 0.1f;
		FrameMark;
		
	}
	return m_restartRequested;
}

void Bwt::Core::Application::InitializeGladLibrary()
{
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		throw Bwt::Core::Debug::Exception::GladInitializeFailException("Fail when program try to load Gald library");
}

Bwt::Core::Color::Color(float r, float g, float b, float a) noexcept
	: r(r), g(g), b(b), a(a)
{
}