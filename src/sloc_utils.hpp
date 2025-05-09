#ifndef SLOC_UTILS_HPP
#define SLOC_UTILS_HPP

#include "sloc_definitions.hpp"

bool compare(const char& orderOption, const FileInfo& a, const FileInfo& b);
void sort_files(std::vector<FileInfo>& file_infos, RunningOpt& run_options);
void usage();
std::string to_lowercase(const std::string& str);
std::string ltrim(const std::string& s, const char* t = " \t\n\r\f\v");
std::string rtrim(const std::string& s, const char* t = " \t\n\r\f\v");
std::string trim(const std::string& s, const char* t = " \t\n\r\f\v");

#endif