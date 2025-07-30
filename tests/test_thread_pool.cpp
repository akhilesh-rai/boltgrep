#include "test_framework.h"
#include "thread_pool.h"
#include <future>
#include <thread>
#include <chrono>
#include <atomic>

void test_thread_pool() {
    TestFramework::test("ThreadPool basic functionality", []() {
        ThreadPool pool(4);
        
        auto future = pool.enqueue([]() {
            return 42;
        });
        
        TestFramework::assert_equal(42, future.get(), "Thread pool should execute task and return result");
    });
    
    TestFramework::test("ThreadPool multiple tasks", []() {
        ThreadPool pool(2);
        
        std::vector<std::future<int>> futures;
        for (int i = 0; i < 10; ++i) {
            futures.push_back(pool.enqueue([i]() {
                return i * 2;
            }));
        }
        
        for (int i = 0; i < 10; ++i) {
            TestFramework::assert_equal(i * 2, futures[i].get(), "All tasks should execute correctly");
        }
    });
    
    TestFramework::test("ThreadPool concurrent execution", []() {
        ThreadPool pool(4);
        std::atomic<int> counter(0);
        
        std::vector<std::future<void>> futures;
        for (int i = 0; i < 20; ++i) {
            futures.push_back(pool.enqueue([&counter]() {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                counter++;
            }));
        }
        
        for (auto& future : futures) {
            future.wait();
        }
        
        TestFramework::assert_equal(20, counter.load(), "All tasks should complete");
    });
    
    TestFramework::test("ThreadPool shutdown", []() {
        ThreadPool pool(2);
        
        auto future = pool.enqueue([]() {
            return 100;
        });
        
        pool.shutdown();
        
        TestFramework::assert_equal(100, future.get(), "Tasks should complete before shutdown");
    });
}
