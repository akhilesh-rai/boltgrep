cmake_minimum_required(VERSION 3.16)
project(cpp-grep-utility VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find threads library
find_package(Threads REQUIRED)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/grep_utility.cpp
    src/file_searcher.cpp
    src/thread_pool.cpp
)

# Header files
set(HEADERS
    include/grep_utility.h
    include/file_searcher.h
    include/thread_pool.h
)

# Create the main executable
add_executable(grep-utility src/main.cpp ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(grep-utility PRIVATE Threads::Threads)

# Compiler-specific flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(grep-utility PRIVATE -Wall -Wextra -O2)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(grep-utility PRIVATE -Wall -Wextra -O2)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(grep-utility PRIVATE /W4 /O2)
endif()

# Enable testing
enable_testing()

# Add test subdirectory
add_subdirectory(tests)
