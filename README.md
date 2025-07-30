# C++ Grep Utility

A high-performance, recursive file search utility implemented in C++ that provides grep-like functionality for searching text patterns in files within a directory tree.

## Features

- **Recursive Directory Search**: Searches through all subdirectories recursively
- **Multi-threaded Processing**: Utilizes all available CPU cores for optimal performance
- **Text File Detection**: Automatically identifies and processes text files while skipping binary files
- **Cross-platform Compatibility**: Works on Windows, Linux, and macOS
- **C++20 Standard**: Modern C++ implementation with standard library only

## Design Overview

### Architecture

The utility follows a modular design with clear separation of concerns:

1. **GrepUtility**: Main orchestrator class that validates inputs and coordinates the search process
2. **FileSearcher**: Core search engine that handles directory traversal and file processing
3. **ThreadPool**: Custom thread pool implementation for concurrent file processing
4. **SearchResult**: Data structure to store search results with file path, line number, and content

### Key Components

#### Thread Pool (`ThreadPool`)
- Custom implementation using C++ standard library
- Configurable number of worker threads (defaults to hardware concurrency)
- Task queue with proper synchronization using mutexes and condition variables
- Graceful shutdown mechanism

#### File Searcher (`FileSearcher`)
- Recursive directory traversal using `std::filesystem`
- Intelligent text file detection based on file extensions and content analysis
- Per-file search with line-by-line processing
- Thread-safe result collection

#### Text File Detection
The utility uses a two-step approach to identify text files:
1. **Extension-based**: Checks against a comprehensive list of known text file extensions
2. **Content-based**: For files without extensions, analyzes the first 512 bytes to determine if they contain mostly printable characters

### Performance Optimizations

- **Concurrent Processing**: Each file is processed in a separate thread
- **Efficient I/O**: Streams are used for memory-efficient file reading
- **Smart Filtering**: Binary files are skipped to avoid unnecessary processing
- **Minimal Memory Footprint**: Results are collected incrementally

## Build Requirements

### Prerequisites

- **C++20 compatible compiler**:
  - GCC 10+ (Linux)
  - Clang 12+ (macOS)
  - MSVC 19.29+ (Visual Studio 2019 16.11+) (Windows)
- **CMake 3.16+**
- **Threads library** (usually included with compiler)

### Supported Platforms

- Windows 10/11 (MSVC, MinGW)
- Linux (GCC, Clang)
- macOS (Clang)

## Building the Project

### Windows (PowerShell)

```powershell
# Clone or extract the project
cd cpp-grep-utility

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -G "Visual Studio 16 2019" -A x64

# Build the project
cmake --build . --config Release

```

### Linux/macOS

```bash
# Navigate to project directory
cd cpp-grep-utility

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the project
make -j$(nproc)

```

## Usage

### Basic Usage

```bash
# Search for word in a specific directory recursively
./grep-utility word /path/to/directory

# Search for phrases with spaces (use quotes) in a specific directory recursively
./grep-utility "hello world" /path/to/directory
```

### Windows Usage

```cmd
# From the build directory
grep-utility.exe "search_term" "C:\path\to\directory"
```

### Output Format

The utility outputs results in the following format:

```
Searching for 'search_term' in directory: /path/to/directory
=================================================
Found 4 matches:

File: /path/to/directory/file1.txt
  Line    1: This line contains search_term
  Line   15: Another line with search_term

File: /path/to/directory/subfolder/file2.cpp
  Line    7: // Comment with search_term
  Line   23: std::string var = "search_term";

Total matches: 4
```

## Testing

The project includes comprehensive unit tests that cover:

- Thread pool functionality and concurrency
- File searching accuracy and edge cases

### Running Tests

```bash

# run the test executable 
./tests/test_grep    # Linux/macOS
tests\test_grep.exe  # Windows
```


