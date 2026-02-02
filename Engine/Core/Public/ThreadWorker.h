#include <cstdint>

namespace Bwt
{
	namespace Core
	{
		class ThreadPool;
		class ThreadWorker
		{
		public:
			ThreadWorker(uint64_t threadId, ThreadPool* threadpool, bool enablePriority = false);
			~ThreadWorker() = default;
			void Work();
		private:
			uint64_t m_threadId;
			ThreadPool* m_threadPool;

			bool m_priorityEnabled = false;
			bool m_shutdownRequested = false;
		};
	}
}
