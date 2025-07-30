#pragma once

#include <functional>
#include <future>
#include <memory>
#include <queue>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <type_traits>

class ThreadPool {
public:
    explicit ThreadPool(size_t thread_count = std::thread::hardware_concurrency());
    ~ThreadPool();

    template<typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args) -> std::future<typename std::invoke_result<F, Args...>::type>;

    void shutdown();

private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex queue_mutex;
    std::condition_variable condition;
    std::atomic<bool> stop;
};

/**
 * @brief Enqueues a task into the thread pool for asynchronous execution.
 * 
 * Accepts any callable and its arguments, wraps it into a packaged task,
 * and places it into the thread queue. The task will be executed by one
 * of the worker threads, and a std::future is returned to retrieve the result.
 * 
 * @tparam F The type of the callable (e.g., lambda, function pointer, functor).
 * @tparam Args The types of the arguments to pass to the callable.
 * @param f The callable to be executed.
 * @param args The arguments to be forwarded to the callable.
 * @return std::future<ReturnType> A future representing the result of the callable.
 * 
 * @throws std::runtime_error if the thread pool has been stopped.
 * 
 * @note This method is thread-safe and can be called concurrently.
 */
template<typename F, typename... Args>
auto ThreadPool::enqueue(F&& f, Args&&... args) -> std::future<typename std::invoke_result<F, Args...>::type> {
    using return_type = typename std::invoke_result<F, Args...>::type;

    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );

    std::future<return_type> res = task->get_future();
    {
        std::unique_lock<std::mutex> lock(queue_mutex);

        if (stop) {
            throw std::runtime_error("enqueue on stopped ThreadPool");
        }

        tasks.emplace([task]() { (*task)(); });
    }
    condition.notify_one();
    return res;
}
