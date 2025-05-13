#ifndef FILE_UTILS_HPP
#define FILE_UTILS_HPP

#include <filesystem>
#include <string>
#include <optional>

#include "sloc_definitions.hpp"

char getPathType(const std::string& strPath);
std::optional<std::string> getExtension(const std::string& strPath);
std::optional<std::string> getExtension(const std::filesystem::directory_entry& dirEntry);
lang_type_e getLangType(const std::string& extension);
int createFileList(const std::string& strPath, bool recursive, std::vector<std::string>& input_list);

#endif
