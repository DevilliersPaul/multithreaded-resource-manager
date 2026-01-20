#pragma once
#include <Logs/LogMacros.h>
#include <mutex>
#include <thread>
#include <unordered_map>

DECLARE_LOG_CATEGORY_EXTERN(THREAD)


class ThreadsManager
{
	static ThreadsManager* m_instance;

public:
	using ThreadID = uint64_t;

	static ThreadsManager* Instance();

	void InitializeThreads();
	void InitializeThreads(int numOfThreadWanted);
	void Update();
	void ShutdownThreads();
	int  GetAvailableThreads() const;
	void PrintThreadId(uint64_t id);

	bool AwaitThread(ThreadID id);
	bool IsThreadActive(ThreadID id);        // Check if a thread with the given ID is still active

	// Launch a thread to execute a member function of a class instance
	template <typename T, typename Func>
	ThreadID LaunchThreadExec(T* instance, Func&& func)
	{
		std::lock_guard lock(m_mutex);
		ThreadID        id = ++m_lastID;
		if (m_threads.size() >= m_numThreads)
		{
			LOG_WARNING(CATEGORY::THREAD, "All thread is used");
			return -1;
		}

		LOG_DEBUG(CATEGORY::THREAD, "Launching thread with ID ", id);
		std::thread t([this, id, instance, func]() {
			(instance->*func)();
			OnThreadFinished(id);
			});
		m_threads.emplace(id, std::move(t));
		return id;
	}

private:
	int                                       m_numThreads;
	ThreadID                                  m_lastID = 0;
	std::mutex                                m_mutex;
	std::unordered_map<ThreadID, std::thread> m_threads;
	std::vector<ThreadID>                     m_finished;

	ThreadsManager() :
		m_numThreads(0) {
	}
	~ThreadsManager() {}

	// Called when a thread finishes its execution
	void OnThreadFinished(ThreadID id);
	void CleanupFinishedThreads();

	// Prevent copying
	ThreadsManager(const ThreadsManager&) = delete;
	ThreadsManager& operator=(const ThreadsManager&) = delete;
};