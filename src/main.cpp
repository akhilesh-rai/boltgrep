#include "grep_utility.h"
#include <iostream>
#include <string>

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " <search_query> <directory_path>" << std::endl;
    std::cout << "  search_query    - The text to search for" << std::endl;
    std::cout << "  directory_path  - The directory to search in (recursively)" << std::endl;
    std::cout << std::endl;
    std::cout << "Example: " << program_name << " \"hello world\" /path/to/directory" << std::endl;
}

int main(int argc, char* argv[]) {
     if (argc != 3) {
        print_usage(argv[0]);
        return 1;
    }
  
    std::string query = argv[1];
    std::string directory_path = argv[2];
    
    try {
        GrepUtility::search(query, directory_path);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
