#pragma once
#include <atomic>
#include <condition_variable>
#include <functional>
#include <future>
#include <Logs/LogMacros.h>
#include <mutex>
#include <queue>
#include <thread>
#include <memory>
#include <unordered_map>

DECLARE_LOG_CATEGORY_EXTERN(THREAD)


namespace Bwt::Core
{
	class ThreadPool
	{
		friend class ThreadWorker;

	public:
		using ThreadID = uint64_t;

		ThreadPool(size_t num_threads = std::thread::hardware_concurrency());

		/// <summary>
		/// Takes a function and its arguments and enqueues it for execution
		/// </summary>
		/// <param name="func"> The function to execute (e.g. ClassName::Function). </param>
		/// <param name="args"> Arguments forwarded to the function. </param>
		/// <returns>A std::future holding the result of the task. </returns>
		template <typename Func, typename... Args>
		auto EnqueueTask(Func&& func, Args&&... args) -> std::future<std::invoke_result_t<Func, Args...>>
		{
			LOG(logDebug, THREAD, "Enqueue new task");
			using ReturnType = std::invoke_result_t<Func, Args...>; // Declare an alias for the type returned

			auto task = std::make_shared<std::packaged_task<ReturnType()>>(std::bind(std::forward<Func>(func), std::forward<Args>(args)...));

			// bind the function and integrate the args into parameter
			std::future<ReturnType> result = task->get_future();
			{
				std::lock_guard<std::mutex> lock(m_mutex); // Protect queue access
				m_queues.emplace([task]() { (*task)(); }); // enqueue task
			}
			m_condition_variable.notify_one();
			return result;
		}

		void ShutDown()
		{
			LOG(logDebug, THREAD, "ThreadPool asked shutdown");
			m_shutdownRequested = true;
			m_condition_variable.notify_all();

			for (auto& t : m_threadPool) {
				if (t && t->joinable())
					t->join();
			}
			m_threadPool.clear();
		}


		// get the number of running threads in the pool
		int size() { return static_cast<int>(m_threadPool.size()); }

		// number of idle threads
		int GetAvailableThreads() const { return m_availableThreads; }
		std::thread& GetThread(int i) { return *m_threadPool[i]; }


	private:
		ThreadID m_lastID = 0; // Id used to identify threads

		std::mutex m_mutex; // Mutex for protecting the queue
		std::condition_variable m_condition_variable; // Condition variable for signaling finished threads

		size_t m_availableThreads = 0;

		std::vector<std::unique_ptr<std::thread>> m_threadPool;
		std::queue<std::function<void()>> m_queues;
		bool m_shutdownRequested = false;

		// Prevent copying
		ThreadPool(const ThreadPool&) = delete;
		ThreadPool& operator=(const ThreadPool&) = delete;
	};

	class ThreadWorker
	{
	public:
		ThreadWorker(uint64_t threadId, ThreadPool* threadpool) :m_threadId(threadId), m_threadPool(threadpool)
		{
		}
		~ThreadWorker() = default;
		void Work()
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
	private:
		uint64_t m_threadId;
		ThreadPool* m_threadPool;

		bool m_shutdownRequested = false;
	};
}