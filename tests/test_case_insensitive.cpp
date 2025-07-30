#include "test_framework.h"
#include "../include/file_searcher.h"
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

void test_case_insensitive_search() {
    // Create a temporary test file
    std::string test_dir = "test_case_insensitive_dir";
    fs::create_directory(test_dir);
    
    std::ofstream test_file(test_dir + "/test_case.txt");
    test_file << "Hello World\n";
    test_file << "HELLO THERE\n";
    test_file << "hello friend\n";
    test_file << "HeLLo MiXeD\n";
    test_file << "goodbye\n";
    test_file.close();
    
    // Test case-sensitive search
    {
        SearchOptions case_sensitive_options(false);
        FileSearcher searcher("hello", case_sensitive_options);
        auto results = searcher.search_directory(test_dir);
        
        TestFramework::assert_equal(1, static_cast<int>(results.size()), 
            "Case-sensitive search should find only 1 match for 'hello'");
        TestFramework::assert_true(results[0].line_content.find("hello friend") != std::string::npos,
            "Should find the lowercase 'hello friend' line");
    }
    
    // Test case-insensitive search
    {
        SearchOptions case_insensitive_options(true);
        FileSearcher searcher("hello", case_insensitive_options);
        auto results = searcher.search_directory(test_dir);
        
        TestFramework::assert_equal(4, static_cast<int>(results.size()), 
            "Case-insensitive search should find 4 matches for 'hello'");
        
        // Verify all expected variations are found
        bool found_hello = false, found_HELLO = false, found_hello_lower = false, found_HeLLo = false;
        for (const auto& result : results) {
            if (result.line_content.find("Hello World") != std::string::npos) found_hello = true;
            else if (result.line_content.find("HELLO THERE") != std::string::npos) found_HELLO = true;
            else if (result.line_content.find("hello friend") != std::string::npos) found_hello_lower = true;
            else if (result.line_content.find("HeLLo MiXeD") != std::string::npos) found_HeLLo = true;
        }
        
        TestFramework::assert_true(found_hello, "Should find 'Hello World'");
        TestFramework::assert_true(found_HELLO, "Should find 'HELLO THERE'");
        TestFramework::assert_true(found_hello_lower, "Should find 'hello friend'");
        TestFramework::assert_true(found_HeLLo, "Should find 'HeLLo MiXeD'");
    }
    
    // Test mixed case query with case-insensitive search
    {
        SearchOptions case_insensitive_options(true);
        FileSearcher searcher("HeLLo", case_insensitive_options);
        auto results = searcher.search_directory(test_dir);
        
        TestFramework::assert_equal(4, static_cast<int>(results.size()), 
            "Case-insensitive search with mixed case query should find 4 matches");
    }
    
    // Clean up
    fs::remove_all(test_dir);
}

void test_case_insensitive() {
    TestFramework::test("Case-insensitive search", test_case_insensitive_search);
}
