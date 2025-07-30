#include "grep_utility.h"
#include "file_searcher.h"
#include <iostream>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;

void GrepUtility::search(const std::string& query, const std::string& path, const SearchOptions& options) {
    if (query.empty()) {
        std::cerr << "Error: Query cannot be empty" << std::endl;
        return;
    }
    
    if (!fs::exists(path)) {
        std::cerr << "Error: Path '" << path << "' does not exist" << std::endl;
        return;
    }
    
    if (!fs::is_directory(path)) {
        std::cerr << "Error: Path '" << path << "' is not a directory" << std::endl;
        return;
    }
    
    std::cout << "Searching for '" << query << "' in directory: " << path << std::endl;
    std::cout << "=================================================" << std::endl;
    
    FileSearcher searcher(query, options);
    auto results = searcher.search_directory(path);
    
    if (results.empty()) {
        std::cout << "No matches found." << std::endl;
        return;
    }
    
    std::cout << "Found " << results.size() << " matches:" << std::endl;
    std::cout << std::endl;
    
    // Group results by file for better readability
    std::string current_file = "";
    for (const auto& result : results) {
        if (result.file_path != current_file) {
            if (!current_file.empty()) {
                std::cout << std::endl;
            }
            current_file = result.file_path;
            std::cout << "File: " << current_file << std::endl;
        }
        
        std::cout << "  Line " << std::setw(4) << result.line_number << ": " 
                  << result.line_content << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "Total matches: " << results.size() << std::endl;
}
