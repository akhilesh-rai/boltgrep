#pragma once

#include <string>
#include "file_searcher.h"

class GrepUtility {
public:
    /**
     * @brief Searches for a query string within all text files in the specified directory.
     * 
     * This method validates the input query and path, then initiates a directory-wide
     * search using a FileSearcher instance. Matching lines are grouped and printed to
     * the standard output, organized by file and line number.
     * 
     * @param query The string pattern to search for. Must not be empty.
     * @param path The path to a directory containing files to search. Must exist and be a directory.
     * 
     * @note Results are printed directly to standard output. If the path is invalid
     *       or no matches are found, appropriate messages are displayed.
     * 
     * @warning Non-text files are automatically skipped. Errors during file access are logged but do not interrupt the search.
     */
    static void search(const std::string &query, const std::string &path, const SearchOptions& options = SearchOptions());
};
