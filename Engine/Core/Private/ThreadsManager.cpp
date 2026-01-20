#include <ThreadsManager.h>

DEFINE_LOG_CATEGORY(THREAD)

ThreadsManager *ThreadsManager::m_instance = nullptr;

ThreadsManager *ThreadsManager::Instance()
{
	if (m_instance == nullptr)
		m_instance = new ThreadsManager();
	return m_instance;
}

void ThreadsManager::InitializeThreads()
{
	m_numThreads = std::thread::hardware_concurrency();
	LOG(logTemp, THREAD, "Initializing ", m_numThreads, " threads.");
}

void ThreadsManager::InitializeThreads(int numOfThreadWanted)
{
	m_numThreads = numOfThreadWanted;
	if (m_numThreads > 1000)
		m_numThreads = 1000;        // Limit to 1000 threads to avoid excessive resource usage

	LOG(logDebug, THREAD, "Initializing ", m_numThreads, " threads.");
}

void ThreadsManager::Update()
{
	CleanupFinishedThreads();
}

void ThreadsManager::ShutdownThreads()
{
	for (auto it = m_threads.begin(); it != m_threads.end(); it++)
	{
		if (it->second.joinable())
		{
			it->second.join();
		}
		m_threads.erase(it);
	}
	LOG(logDebug, THREAD, "All threads have been shut down.");
}

int ThreadsManager::GetAvailableThreads() const
{
	return m_numThreads - m_threads.size();
}

void ThreadsManager::PrintThreadId(uint64_t id)
{
	std::lock_guard lock(m_mutex);
	if (m_threads.find(id) != m_threads.end())
	{
		if (m_threads.at(id).get_id() == std::thread::id())
		{
			LOG(logDebug, THREAD, "Thread with ID ", id, " doesn't exist.");
		}
		else
		{
			LOG(logDebug, THREAD, "Thread with ID ", id, " is ", m_threads.at(id).get_id());
		}
	}
}

bool ThreadsManager::AwaitThread(ThreadID id)
{
	std::thread t;
	{
		std::lock_guard lock(m_mutex);
		auto            it = m_threads.find(id);

		if (it == m_threads.end())
		{
			return false;
		}
		t = std::move(it->second);
		m_threads.erase(it);
	}

	if (t.joinable())
	{
		t.join();
		return true;
	}
	return false;
}

bool ThreadsManager::IsThreadActive(ThreadID id)
{
	std::lock_guard lock(m_mutex);
	return m_threads.find(id) != m_threads.end();
}

void ThreadsManager::OnThreadFinished(ThreadID id)
{
	m_numThreads++;        // Increment available thread count
	std::lock_guard lock(m_mutex);
	LOG(logDebug, THREAD, "Thread with ID ", id, " has finished execution.");
	m_finished.push_back(id);
}

void ThreadsManager::CleanupFinishedThreads()
{
	std::lock_guard lock(m_mutex);
	while (!m_finished.empty())
	{
		ThreadID id = m_finished.front();
		m_finished.pop_back();

		auto it = m_threads.find(id);
		if (it != m_threads.end())
		{
			if (it->second.joinable())
				it->second.join();
			m_threads.erase(it);
		}
	}
}
