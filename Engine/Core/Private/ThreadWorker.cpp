#include "ThreadWorker.h"
#include <ThreadsManager.h>
#include <mutex>
#include <functional>

Bwt::Core::ThreadWorker::ThreadWorker(uint64_t threadId, ThreadPool* threadpool,bool enablePriority)
	:m_threadId(threadId), m_threadPool(threadpool), m_priorityEnabled(enablePriority)
{
}

void Bwt::Core::ThreadWorker::Work()
{
	while (!m_shutdownRequested || !m_threadPool->m_shutdownRequested)
	{
		std::shared_ptr<Job> job;
		std::deque<std::shared_ptr<Job>>::iterator iterator;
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
				if (m_priorityEnabled)
				{
					for (std::deque<std::shared_ptr<Job>>::iterator it = m_threadPool->m_queues.begin() ; it != m_threadPool->m_queues.end(); ++it)
					{
						if (!job || job->m_priority > (*it)->m_priority)
						{
							job = (*it);
							iterator = it;
						}
					}
					m_threadPool->m_queues.erase(iterator);
				}
				else
				{
					LOG(logDebug, THREAD, "Thread : ", m_threadId, " Take new task");
					job = m_threadPool->m_queues.front();
					m_threadPool->m_queues.pop_front();
				}
			}
		}

		if (job)
			job->m_func();
	}
}