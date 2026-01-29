#pragma once

#include <string>
#include <map>
#include <memory>
#include "Interface.h"
#include <Debug.h>
#include <ThreadsManager.h>
#include <Logs/LogMacros.h>

DECLARE_LOG_CATEGORY_EXTERN(LogResourceManager)

namespace Bwt
{
	namespace Resources
	{
		class Shader;
		class Mesh;
		class Texture;

		class ResourceManager
		{
			friend class IResource;

			std::map<std::string, std::unique_ptr<IResource>> resources;
			std::mutex m_uploadQueueMutex;
			std::vector<IResource*> m_uploadQueue;


			static ResourceManager* m_instance;

			Bwt::Core::ThreadPool* m_threadpool;

		public:
			static ResourceManager* Instance();

			ResourceManager()
			{
				m_threadpool = new Bwt::Core::ThreadPool(10);
			}
			~ResourceManager() {};
			// -------------------------------------------------------------------------------- //    
			// Basic Constructor 
			// -------------------------------------------------------------------------------- //

			/// <summary>
			/// Create a resource from the template and add in the list by the name.
			/// </summary>
			/// <param name="name"> : Name of the resource in string.</param>
			/// <returns> Return an reference of the instance after creation.</returns>
			//template <typename T>
			//T* Create(const std::string& name)
			//{
			//	Bwt::Core::Debug::AssertFunction(std::is_base_of<IResource, T>::value); // T must inherit from IResource

			//	auto it = resources.find(name);
			//	if (it != resources.end())
			//	{
			//		resources.erase(it);
			//	}

			//	T* newResource = new T();
			//	resources[name] = std::unique_ptr<IResource>(newResource);

			//	return newResource;
			//}

			/// <summary>
			/// Create a Texture from the template and add in the list by the name.
			/// </summary>
			/// <param name="name"> : Name of the resource in string.</param>
			/// <param name="path"> : The path of the resource in filesystem::path.</param>
			/// <param name="params"> : Optional parameter if you want personalised it resource.</param>
			/// <returns>Return an reference of the instance after creation.</returns>
			static Texture* CreateTexture(const std::string& name, const std::string& path);

			static Shader* CreateShader(const std::string& name, const std::string& pathFrag, const std::string& pathVertex);

			static Mesh* CreateMesh(const std::string& name, const std::string& path);

			static void UploadRessource(size_t maxPerFrame = 2);


			/// <summary>
			/// Get a resource from the the list by the name.
			/// </summary>
			/// <param name="name"> : Name of the resource in string.</param>
			/// <returns> Return an reference of the instance if it exist , otherwise it return nullptr </returns>
			template <typename T>
			static T* Get(const std::string& name)
			{
				if (!std::is_base_of_v<IResource, T>) return nullptr;// T must inherit from IResource
				ResourceManager* resourceManager = ResourceManager::Instance();

				auto it = resourceManager->resources.find(name);
				if (it != resourceManager->resources.end())
				{
					T* resource = static_cast<T*>(it->second.get());
					if (resource->result.valid())
					{
						resource->result.get();
					}
					return resource;
				}
				return nullptr;
			}

			/// <summary>
			/// Delete an resources if it exist by the name
			/// </summary>
			/// <param name="name"> : Name of the resource in string.</param>
			/// <returns> Return true if find and deleted, return false if resources doesn't exist. </returns>
			inline bool Delete(const std::string& name)
			{
				return resources.erase(name) > 0;
			}

		private:
			std::string GenerateUniqueAssetName(const std::string& baseName)
			{
				std::string uniqueName = baseName;
				int         counter = 1;

				while (resources.find(uniqueName) != resources.end())
				{
					std::stringstream ss;
					ss << baseName << "_" << counter;
					uniqueName = ss.str();
					++counter;
				}

				return uniqueName;
			}

			// Source - https://stackoverflow.com/a
			// Posted by Max, modified by community. See post 'Timeline' for change history
			// Retrieved 2026-01-28, License - CC BY-SA 4.0

			template <typename T>
			static void remove(std::vector<T>& vec, std::size_t pos)
			{
				std::vector<T>::iterator it = vec.begin();
				std::advance(it, pos);
				vec.erase(it);
			}

		public:
			void PushUploadQueue(IResource* resource)
			{
				m_uploadQueueMutex.lock();
				m_uploadQueue.push_back(resource);
				m_uploadQueueMutex.unlock();
			}
		};
	}
}