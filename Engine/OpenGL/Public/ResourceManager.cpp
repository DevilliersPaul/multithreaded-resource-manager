#include "ResourceManager.h"

using namespace Bwt::Resources;

ResourceManager* ResourceManager::m_instance = nullptr;

ResourceManager* Bwt::Resources::ResourceManager::Instance()
{
	if (m_instance == nullptr)
		m_instance = new ResourceManager();
	return m_instance;
}
