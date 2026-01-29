#include "ResourceManager.h"
#include <Textures.h>
#include <shader.h>
#include <Mesh.h>
#include <CommonInclude.h>

DEFINE_LOG_CATEGORY_WITH_COLOR(LogResourceManager)

using namespace Bwt::Resources;

ResourceManager* ResourceManager::m_instance = nullptr;

ResourceManager* Bwt::Resources::ResourceManager::Instance()
{
	if (m_instance == nullptr)
		m_instance = new ResourceManager();
	return m_instance;
}

Texture* Bwt::Resources::ResourceManager::CreateTexture(const std::string& name, const std::string& path)
{
	ZoneScoped;
	ResourceManager* resourceManager = ResourceManager::Instance();
	std::string    newAssetName = name;
	auto it = resourceManager->resources.find(name);
	if (it != resourceManager->resources.end())
	{
		newAssetName = resourceManager->GenerateUniqueAssetName(name);
		LOG(logWarning, LogResourceManager, name, " is already taken, new name set : ", newAssetName);
	}

	Texture* newResource = new Texture();
	newResource->result = resourceManager->m_threadpool->EnqueueTask(&Texture::LoadTexture, newResource, path);

	resourceManager->resources.emplace(newAssetName, std::unique_ptr<IResource>(newResource));

	resourceManager->m_uploadQueueMutex.lock();
	resourceManager->m_uploadQueue.push_back(newResource);
	resourceManager->m_uploadQueueMutex.unlock();

	return newResource;
}

Shader* Bwt::Resources::ResourceManager::CreateShader(const std::string& name, const std::string& pathFrag, const std::string& pathVertex)
{
	ZoneScoped;
	ResourceManager* resourceManager = ResourceManager::Instance();
	std::string    newAssetName = name;
	auto it = resourceManager->resources.find(name);
	if (it != resourceManager->resources.end())
	{
		newAssetName = resourceManager->GenerateUniqueAssetName(name);
	}
	Shader* newResource = new Shader();
	newResource->result = resourceManager->m_threadpool->EnqueueTask(&Shader::LoadShaderVertFragShader, newResource, pathVertex.c_str(), pathFrag.c_str());

	resourceManager->resources.emplace(newAssetName, std::unique_ptr<IResource>(newResource));

	resourceManager->m_uploadQueueMutex.lock();
	resourceManager->m_uploadQueue.push_back(newResource);
	resourceManager->m_uploadQueueMutex.unlock();

	return newResource;
}

Mesh* Bwt::Resources::ResourceManager::CreateMesh(const std::string& name, const std::string& path)
{
	//Bwt::Core::Debug::AssertFunction(std::is_base_of<IResource, T>::value); // T must inherit from IResource

	ZoneScoped;
	ResourceManager* resourceManager = ResourceManager::Instance();
	std::string    newAssetName = name;
	auto it = resourceManager->resources.find(name);
	if (it != resourceManager->resources.end())
	{
		newAssetName = resourceManager->GenerateUniqueAssetName(name);
	}

	Mesh* newResource = new Mesh();

	newResource->result = resourceManager->m_threadpool->EnqueueTask(&Mesh::LoadFromOBJ, newResource, path);
	resourceManager->resources.emplace(newAssetName, std::unique_ptr<IResource>(newResource));

	resourceManager->m_uploadQueueMutex.lock();
	resourceManager->m_uploadQueue.push_back(newResource);
	resourceManager->m_uploadQueueMutex.unlock();
	return newResource;
}
void Bwt::Resources::ResourceManager::UploadRessource()
{
	ZoneScoped;
	ResourceManager* resourceManager = ResourceManager::Instance();

	if (resourceManager->m_uploadQueue.size() == 0) return;

	std::vector<size_t> removePos;
	resourceManager->m_uploadQueueMutex.lock();
	for (size_t i = 0 ; i < resourceManager->m_uploadQueue.size(); ++i)
	{
		if (!resourceManager->m_uploadQueue[i]->result.valid())
		{
			removePos.push_back(i);
			continue;
		}
		if (resourceManager->m_uploadQueue[i]->result.wait_for(std::chrono::nanoseconds(0)) == std::future_status::ready)
		{
			resourceManager->m_uploadQueue[i]->UploadGPU();
			removePos.push_back(i);
		}
	}

	for (size_t i = removePos.size(); i > 0; --i)
	{
		remove(resourceManager->m_uploadQueue, removePos[i - 1]);
	}
	resourceManager->m_uploadQueueMutex.unlock();

	LOG(logInfo, LogResourceManager, removePos.size(), " element uploaded");
}
