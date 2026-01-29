#pragma once

#include <future>

namespace Bwt
{
	namespace Resources
	{
		class IResource
		{
		public:
			virtual ~IResource() {}

		protected:
			friend class ResourceManager;
			std::future<void> result;
			virtual void UploadGPU() = 0;
		};
	}
}