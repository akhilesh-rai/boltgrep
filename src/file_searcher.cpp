#include "file_searcher.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <future>
#include <mutex>
#include <algorithm>

namespace fs = std::filesystem;

FileSearcher::FileSearcher(const std::string& query, const SearchOptions& options) 
    : query_(query), options_(options), thread_pool_(std::make_unique<ThreadPool>()) {
    if (options_.case_insensitive) {
        query_lower_ = to_lower(query_);
    }
}

std::vector<SearchResult> FileSearcher::search_directory(const std::string& directory_path) {
    std::vector<std::string> files = get_all_files(directory_path);
    std::vector<SearchResult> results;
    std::mutex results_mutex;
    
    std::vector<std::future<std::vector<SearchResult>>> futures;
    
    // Submit file search tasks to thread pool
    for (const auto& file : files) {
        if (is_text_file(file)) {
            futures.push_back(thread_pool_->enqueue([this, file]() {
                return search_file(file);
            }));
        }
    }
    
    // Collect results from all threads
    for (auto& future : futures) {
        try {
            auto file_results = future.get();
            std::lock_guard<std::mutex> lock(results_mutex);
            results.insert(results.end(), file_results.begin(), file_results.end());
        } catch (const std::exception& e) {
            std::cerr << "Error processing file: " << e.what() << std::endl;
        }
    }
    
    return results;
}

std::vector<std::string> FileSearcher::get_all_files(const std::string& directory_path) {
    std::vector<std::string> files;
    
    try {
        fs::recursive_directory_iterator it(directory_path, fs::directory_options::skip_permission_denied);
        fs::recursive_directory_iterator end;

        while (it != end) {
            try {
                if (it->is_regular_file()) {
                    files.push_back(it->path().string());
                }
                ++it;  // manually increment inside try-catch
            } catch (const fs::filesystem_error& e) {
                std::cerr << "Error during iteration: " << e.what() << std::endl;
                std::error_code ec;
                it.increment(ec);  // force skip on error and keep going
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Failed to initialize directory iterator: " << e.what() << std::endl;
    }
    
    return files;
}

std::vector<SearchResult> FileSearcher::search_file(const std::string& file_path) {
    std::vector<SearchResult> results;
    std::ifstream file(file_path);
    
    if (!file.is_open()) {
        return results;
    }
    
    std::string line;
    int line_number = 1;
    
    while (std::getline(file, line)) {
        if (matches_query(line)) {
            results.emplace_back(file_path, line_number, line);
        }
        line_number++;
    }
    
    return results;
}

bool FileSearcher::is_text_file(const std::string& file_path) {
    // Simple heuristic: check file extension and try to read first few bytes
    std::string extension = fs::path(file_path).extension().string();
    
    // Common text file extensions
    static const std::vector<std::string> text_extensions = {
        ".txt", ".cpp", ".c", ".h", ".hpp", ".py", ".java" , 
        ".html", ".css", ".xml", ".md", ".rst", ".log", ".cfg",
        ".ini", ".yml", ".yaml", ".sh", ".bat", ".ps1", ".sql", ".cs",
        ".php", ".rb", ".go", ".rs", ".swift", ".kt", ".scala", ".pl",
        ".r", ".m", ".asm", ".s", ".tex", ".bib", ".csv", ".tsv"
    };
    
    // Convert extension to lowercase
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
    
    if (std::find(text_extensions.begin(), text_extensions.end(), extension) != text_extensions.end()) {
        return true;
    }
    
    // If no extension or unknown extension, try to read first few bytes
    if (extension.empty() || extension == ".") {
        std::ifstream file(file_path, std::ios::binary);
        if (file.is_open()) {
            char buffer[512];
            file.read(buffer, sizeof(buffer));
            std::streamsize bytes_read = file.gcount();
            
            // Check if the file contains mostly printable characters
            int printable_count = 0;
            for (std::streamsize i = 0; i < bytes_read; ++i) {
                if (std::isprint(static_cast<unsigned char>(buffer[i])) || 
                    std::isspace(static_cast<unsigned char>(buffer[i]))) {
                    printable_count++;
                }
            }
            
            // If more than 95% are printable, consider it a text file
            return bytes_read > 0 && (static_cast<double>(printable_count) / bytes_read) > 0.95;
        }
    }
    
    return false;
}

std::string FileSearcher::to_lower(const std::string& str) const {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

bool FileSearcher::matches_query(const std::string& line) const {
    if (options_.case_insensitive) {
        std::string line_lower = to_lower(line);
        return line_lower.find(query_lower_) != std::string::npos;
    } else {
        return line.find(query_) != std::string::npos;
    }
}
