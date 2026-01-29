#include "ThreadWorker.h"
#include <ThreadsManager.h>
#include <mutex>
#include <functional>

Bwt::Core::ThreadWorker::ThreadWorker(uint64_t threadId, ThreadPool* threadpool)
	:m_threadId(threadId), m_threadPool(threadpool)
{
}

void Bwt::Core::ThreadWorker::Work()
{
	while (!m_shutdownRequested || !m_threadPool->m_shutdownRequested)
	{
		std::function<void()> func;
		{
			std::unique_lock<std::mutex> lock(m_threadPool->m_mutex);
			m_threadPool->m_availableThreads++;
			m_threadPool->m_condition_variable.wait(lock, [this] { return m_threadPool->m_shutdownRequested || !m_threadPool->m_queues.empty(); }); // Check if shutdown requested or pool is not empty
			m_threadPool->m_availableThreads--;
			if (m_threadPool->m_shutdownRequested && m_threadPool->m_queues.empty())
			{
				LOG(logDebug, THREAD, "Thread : ", m_threadId, " shutdown");
				return;
			}

			if (!m_threadPool->m_queues.empty())
			{
				LOG(logDebug, THREAD, "Thread : ", m_threadId, " Take new task");
				func = m_threadPool->m_queues.front();
				m_threadPool->m_queues.pop();
			}
		}

		if (func)
			func();
	}
}