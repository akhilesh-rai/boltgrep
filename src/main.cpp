#include "grep_utility.h"
#include <iostream>
#include <string>
#include <vector>

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [OPTIONS] <search_query> <directory_path>" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -i, --ignore-case   Perform case-insensitive matching" << std::endl;
    std::cout << "  -h, --help          Display this help message" << std::endl;
    std::cout << std::endl;
    std::cout << "Arguments:" << std::endl;
    std::cout << "  search_query        The text to search for" << std::endl;
    std::cout << "  directory_path      The directory to search in (recursively)" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  " << program_name << " \"hello world\" /path/to/directory" << std::endl;
    std::cout << "  " << program_name << " -i \"Hello World\" /path/to/directory" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }
    
    // Parse command line arguments
    std::vector<std::string> args(argv, argv + argc);
    SearchOptions options;
    std::string query;
    std::string directory_path;
    
    int arg_index = 1;
    
    // Parse options
    while (arg_index < argc && args[arg_index][0] == '-')
    {
        std::string arg = args[arg_index];
        
        if (arg == "-i" || arg == "--ignore-case") {
            options.case_insensitive = true;
        } else if (arg == "-h" || arg == "--help") {
            print_usage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown option: " << arg << std::endl;
            print_usage(argv[0]);
            return 1;
        }
        arg_index++;
    }
    
    // Check if we have enough remaining arguments
    if (arg_index + 2 > argc) {
        std::cerr << "Error: Missing required arguments" << std::endl;
        print_usage(argv[0]);
        return 1;
    }
    
    query = args[arg_index];
    directory_path = args[arg_index + 1];
    
    try {
        GrepUtility::search(query, directory_path, options);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
