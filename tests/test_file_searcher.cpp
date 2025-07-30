#include "test_framework.h"
#include "file_searcher.h"
#include <filesystem>
#include <fstream>
#include <cstdlib>

namespace fs = std::filesystem;

void test_file_searcher() {
    // Create a temporary directory for testing
    std::string temp_dir = "test_temp_dir";
    fs::create_directory(temp_dir);
    
    // Create test files
    std::ofstream file1(temp_dir + "/file1.txt");
    file1 << "Hello world\n";
    file1 << "This is a test file\n";
    file1 << "Hello again\n";
    file1.close();
    
    std::ofstream file2(temp_dir + "/file2.cpp");
    file2 << "#include <iostream>\n";
    file2 << "int main() {\n";
    file2 << "    std::cout << \"Hello world\" << std::endl;\n";
    file2 << "    return 0;\n";
    file2 << "}\n";
    file2.close();
    
    // Create subdirectory
    fs::create_directory(temp_dir + "/subdir");
    std::ofstream file3(temp_dir + "/subdir/file3.h");
    file3 << "#pragma once\n";
    file3 << "void hello_function();\n";
    file3.close();
    
    TestFramework::test("FileSearcher basic search", [&]() {
        FileSearcher searcher("Hello");
        auto results = searcher.search_directory(temp_dir);
        
        TestFramework::assert_true(results.size() >= 2, "Should find at least 2 matches for 'Hello'");
        
        bool found_file1 = false, found_file2 = false;
        for (const auto& result : results) {
            if (result.file_path.find("file1.txt") != std::string::npos) {
                found_file1 = true;
            }
            if (result.file_path.find("file2.cpp") != std::string::npos) {
                found_file2 = true;
            }
        }
        
        TestFramework::assert_true(found_file1, "Should find match in file1.txt");
        TestFramework::assert_true(found_file2, "Should find match in file2.cpp");
    });
    
    TestFramework::test("FileSearcher no matches", [&]() {
        FileSearcher searcher("nonexistent_string");
        auto results = searcher.search_directory(temp_dir);
        
        TestFramework::assert_equal(static_cast<size_t>(0), results.size(), "Should find no matches for nonexistent string");
    });
    
    TestFramework::test("FileSearcher line numbers", [&]() {
        FileSearcher searcher("Hello");
        auto results = searcher.search_directory(temp_dir);
        
        bool found_correct_line_number = false;
        for (const auto& result : results) {
            if (result.file_path.find("file1.txt") != std::string::npos && 
                result.line_content.find("Hello world") != std::string::npos) {
                TestFramework::assert_equal(1, result.line_number, "First 'Hello world' should be on line 1");
                found_correct_line_number = true;
            }
        }
        
        TestFramework::assert_true(found_correct_line_number, "Should find correct line number");
    });
    
    TestFramework::test("FileSearcher recursive search", [&]() {
        FileSearcher searcher("hello_function");
        auto results = searcher.search_directory(temp_dir);
        
        TestFramework::assert_true(results.size() >= 1, "Should find match in subdirectory");
        
        bool found_subdir_file = false;
        for (const auto& result : results) {
            if (result.file_path.find("subdir") != std::string::npos) {
                found_subdir_file = true;
            }
        }
        
        TestFramework::assert_true(found_subdir_file, "Should find match in subdirectory");
    });
    
    // Clean up
    fs::remove_all(temp_dir);
}
