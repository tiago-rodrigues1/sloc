#ifndef SORTING_HPP
#define SORTING_HPP
#include "file_info.hpp"
#include "running_opt.hpp"



bool compare(const char& orderOption, const FileInfo& a, const FileInfo& b);
void sort_files(std::vector<FileInfo>& file_infos, RunningOpt& run_options);





#endif