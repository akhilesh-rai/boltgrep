#include "test_framework.h"

// Forward declarations
void test_thread_pool();
void test_file_searcher();
void test_case_insensitive();

int main() {
    std::cout << "Running C++ Grep Utility Tests" << std::endl;
    std::cout << "==============================" << std::endl;
    
    test_thread_pool();
    test_file_searcher();
    test_case_insensitive();
    
    TestFramework::print_results();
    return TestFramework::get_exit_code();
}
