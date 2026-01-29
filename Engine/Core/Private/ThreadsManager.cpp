#include <ThreadsManager.h>
#include <ThreadWorker.h>

DEFINE_LOG_CATEGORY_WITH_COLOR(THREAD, Colors::RED)

Bwt::Core::ThreadPool::ThreadPool(size_t num_threads)
{
	if (num_threads > 1000)
		num_threads = 1000;

	std::lock_guard lock(m_mutex);
	for (int i = 0; i < num_threads; ++i)
	{
		auto worker = std::make_shared<ThreadWorker>(i, this);

		std::thread t([worker]() { worker->Work(); }); // shared_ptr

		m_threadPool.emplace_back(std::make_unique<std::thread>(std::move(t)));

		LOG(logDebug, THREAD, "Thread ", i, " Initialized.");
	}
	LOG(logDebug, THREAD, "Initializing ", num_threads, " threads.");
}

void Bwt::Core::ThreadPool::ShutDown()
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
