#pragma once

#include <future>

namespace Bwt
{
	namespace Resources
	{
		enum class Status
		{
			None,
			Loading,
			CPU_Only,
			Finish
		};
		class IResource
		{
		public:
			virtual ~IResource() {}

		protected:
			friend class ResourceManager;
			std::future<void> result;
			Status status = Status::None;
			virtual void UploadGPU() = 0;
		};
	}
}