#ifndef SLOC_UTILS_HPP
#define SLOC_UTILS_HPP

#include "file_info.hpp"
#include "sloc_definitions.hpp"

bool compare(const char& orderOption, const FileInfo& a, const FileInfo& b);
void sort_files(std::vector<FileInfo>& file_infos, RunningOpt& run_options);
void usage();
std::string to_lowercase(const std::string& str);

#endif