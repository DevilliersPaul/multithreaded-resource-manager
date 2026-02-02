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
		// Forward declaration
		class Shader;
		class Mesh;
		class Texture;

		class ResourceManager
		{
			friend class IResource;

			std::map<std::string, std::unique_ptr<IResource>> resources; // All resource
			std::mutex m_uploadQueueMutex; 
			std::vector<IResource*> m_uploadQueue; // Uploaded queue called every frame

			static ResourceManager* m_instance;

			Bwt::Core::ThreadPool* m_threadpool;

		public:
			static ResourceManager* Instance();

			static void Clear();

			ResourceManager()
			{
				m_threadpool = new Bwt::Core::ThreadPool(1);
			}
			~ResourceManager() {
				m_threadpool->ShutDown();
			};
			// -------------------------------------------------------------------------------- //    
			// Basic Constructor 
			// -------------------------------------------------------------------------------- //

			/// <summary>
			/// Create a Texture
			/// </summary>
			/// <param name="name">Name given</param>
			/// <param name="path">File Path</param>
			/// <returns>Texture pointer</returns>
			static Texture* CreateTexture(const std::string& name, const std::string& path);

			/// <summary>
			/// Create a Shader
			/// </summary>
			/// <param name="name">Name given</param>
			/// <param name="pathFrag">Fragment file path</param>
			/// <param name="pathVertex">Vertex file path</param>
			/// <returns>Shader pointer</returns>
			static Shader* CreateShader(const std::string& name, const  const char* pathFrag, const  const char* pathVertex);

			/// <summary>
			/// Create a Mesh
			/// </summary>
			/// <param name="name">Name given</param>
			/// <param name="path">File path</param>
			/// <returns>Mesh pointer</returns>
			static Mesh* CreateMesh(const std::string& name, const std::string& path);

			/// <summary>
			/// Called very frame at the beginning of the loop
			/// </summary>
			/// <param name="maxPerFrame">max uploaded Resource to the GPU in each frame</param>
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

				ZoneScoped;

				ResourceManager* resourceManager = ResourceManager::Instance();

				auto it = resourceManager->resources.find(name);
				if (it != resourceManager->resources.end())
				{
					T* resource = static_cast<T*>(it->second.get());
					if (resource->result.valid())
					{
						resource->result.get();
					}
					it->second.get()->UploadGPU();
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
			/// <summary>
			/// Generate a Unique name
			/// </summary>
			/// <param name="baseName">Original name</param>
			/// <returns>New name exemple : (enter)resourceName -> (OutPut) resourceName_1 </returns>
			std::string GenerateUniqueAssetName(const std::string& baseName);

			// Source - https://stackoverflow.com/a
			// Posted by Max, modified by community. See post 'Timeline' for change history
			// Retrieved 2026-01-28, License - CC BY-SA 4.0

			/// <summary>
			/// Remove an element from a vector list
			/// </summary>
			/// <param name="vec">the vector </param>
			/// <param name="pos">the index of the element need to be removed</param>
			template <typename T>
			static void remove(std::vector<T>& vec, std::size_t pos)
			{
				std::vector<T>::iterator it = vec.begin();
				std::advance(it, pos);
				vec.erase(it);
			}

			/// <summary>
			/// Add resource in upload queue
			/// </summary>
			/// <param name="resource">resource need to be added in the queue</param>
			void PushUploadQueue(IResource* resource);
		};
	}
}