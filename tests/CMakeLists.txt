# Test CMakeLists.txt
cmake_minimum_required(VERSION 3.16)

# Create a library from the source files (excluding main.cpp)
add_library(grep_lib 
    ../src/grep_utility.cpp
    ../src/file_searcher.cpp
    ../src/thread_pool.cpp
)

target_include_directories(grep_lib PUBLIC ../include)
target_link_libraries(grep_lib PUBLIC Threads::Threads)

# Test executable
add_executable(test_grep 
    test_main.cpp
    test_file_searcher.cpp
    test_thread_pool.cpp
    test_case_insensitive.cpp
    test_framework.cpp
)

target_link_libraries(test_grep PRIVATE grep_lib)

# Add test
add_test(NAME grep_tests COMMAND test_grep)
