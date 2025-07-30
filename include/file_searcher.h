#pragma once

#include <string>
#include <vector>
#include <memory>
#include "thread_pool.h"

struct SearchResult {
    std::string file_path;
    int line_number;
    std::string line_content;
    
    SearchResult(const std::string& path, int line_num, const std::string& content)
        : file_path(path), line_number(line_num), line_content(content) {}
};

class FileSearcher {
public:
    explicit FileSearcher(const std::string& query);
    
    /**
     * @brief Searches all text files within a given directory for matches.
     * 
     * This function recursively scans the provided directory for all text files,
     * and concurrently searches each file using a thread pool. The results from
     * all matching files are aggregated and returned as a vector.
     * 
     * @param directory_path The path to the directory to search.
     * @return std::vector<SearchResult> A collection of search results from all matching files.
     * 
     * @note Only files identified as text files are searched. Non-text files are skipped.
     * @throws May log errors to stderr if file reading or searching fails, but exceptions are caught internally.
     */
    std::vector<SearchResult> search_directory(const std::string& directory_path);
    
private:
    std::string query_;
    std::unique_ptr<ThreadPool> thread_pool_;
    
    std::vector<std::string> get_all_files(const std::string& directory_path);
    std::vector<SearchResult> search_file(const std::string& file_path);
    bool is_text_file(const std::string& file_path);
};
