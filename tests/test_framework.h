#pragma once

#include <iostream>
#include <string>
#include <functional>
#include <vector>

class TestFramework {
public:
    static void test(const std::string& name, std::function<void()> test_func) {
        try {
            test_func();
            std::cout << "[PASS] " << name << std::endl;
            passed_tests++;
        } catch (const std::exception& e) {
            std::cout << "[FAIL] " << name << ": " << e.what() << std::endl;
            failed_tests++;
        }
        total_tests++;
    }
    
    static void assert_true(bool condition, const std::string& message) {
        if (!condition) {
            throw std::runtime_error(message);
        }
    }
    
    static void assert_equal(const std::string& expected, const std::string& actual, const std::string& message) {
        if (expected != actual) {
            throw std::runtime_error(message + " (expected: '" + expected + "', actual: '" + actual + "')");
        }
    }
    
    static void assert_equal(int expected, int actual, const std::string& message) {
        if (expected != actual) {
            throw std::runtime_error(message + " (expected: " + std::to_string(expected) + ", actual: " + std::to_string(actual) + ")");
        }
    }
    
    static void assert_equal(size_t expected, size_t actual, const std::string& message) {
        if (expected != actual) {
            throw std::runtime_error(message + " (expected: " + std::to_string(expected) + ", actual: " + std::to_string(actual) + ")");
        }
    }
    
    static void print_results() {
        std::cout << "\n=== Test Results ===" << std::endl;
        std::cout << "Total tests: " << total_tests << std::endl;
        std::cout << "Passed: " << passed_tests << std::endl;
        std::cout << "Failed: " << failed_tests << std::endl;
        
        if (failed_tests == 0) {
            std::cout << "All tests passed!" << std::endl;
        }
    }
    
    static int get_exit_code() {
        return failed_tests > 0 ? 1 : 0;
    }
    
private:
    static int total_tests;
    static int passed_tests;
    static int failed_tests;
};
