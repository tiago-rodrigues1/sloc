#include <unordered_map>

#include "file_utils.hpp"
#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"

#include <iostream>

namespace fs = std::filesystem;

/**
 * This function maps file extensions to their respective language types (C, C++, etc.).
 * If the extension is not recognized, it returns lang_type_e::UNDEF.
 * 
 * @param extension The file extension to check (e.g., ".cpp", ".h").
 * @return The corresponding language type (C, C++, H, HPP, or UNDEF if not recognized).
 */
lang_type_e getLangType(const std::string& extension) {
  std::unordered_map<std::string, lang_type_e> supportedLangs{ { ".c", lang_type_e::C },
                                                               { ".cpp", lang_type_e::CPP },
                                                               { ".h", lang_type_e::H },
                                                               { ".hpp", lang_type_e::HPP } };

  auto it = supportedLangs.find(extension);

  if(it != supportedLangs.end()){
    return it->second;
  }

  return lang_type_e::UNDEF;
}

/** 
 * This function iterates over the provided directory iterator, checking for valid source code files.
 * If a file has a recognized extension (C, C++, etc.), it adds it to the input list.
 * 
 * @tparam DirIterator The type of the directory iterator (either regular or recursive).
 * @param it The directory iterator.
 * @param input_list The list to store valid file paths.
 * @param counter_file The counter for the number of valid files found.
 */
template <class DirIterator>
void iterateDir(DirIterator it, std::vector<std::string>& input_list, int* counter_file) {
  for (fs::directory_entry const& dir_entry : it) {
    if (!dir_entry.is_regular_file()) {
      continue;
    }

    std::optional<std::string> extension{ getExtension(dir_entry) };
    if (extension.has_value() and getLangType(extension.value()) != lang_type_e::UNDEF) {
      input_list.push_back(dir_entry.path().string());
      *counter_file += 1;
    }
  }
}

/** 
 * This function collects file paths from the provided directory and adds them to the input list.
 * If the 'recursive' flag is true, it will also search subdirectories.
 * 
 * @param str_path The directory path to start the search from.
 * @param recursive Whether to search recursively in subdirectories.
 * @param input_list The list to store the file paths.
 * @return The number of files found.
 */
int createFileList(const std::string& str_path,
                   bool recursive,
                   std::vector<std::string>& input_list) {
  fs::path p{ str_path };
  int counterFile{ 0 };

  if (recursive) {
    iterateDir(fs::recursive_directory_iterator(p), input_list, &counterFile);
  } else {
    iterateDir(fs::directory_iterator(p), input_list, &counterFile);
  }

  return counterFile;
}

/**
 * This function checks whether the specified path is a regular file or a directory.
 * 
 * @param str_path The path to check.
 * @return 'd' for directory, 'f' for regular file, or ' ' for an unknown type.
 */
char getPathType(const std::string& str_path) {
  fs::path p{ str_path };
  fs::file_type fileType{ fs::status(p).type() };

  if (fileType == fs::file_type::directory) {
    return 'd';
  } else if (fileType == fs::file_type::regular) {
    return 'f';
  }

  return ' ';
}

/** 
 * This function retrieves the file extension of a regular file, if available.
 * 
 * @param str_path The path to the file.
 * @return The file extension in lowercase, or an empty optional if not a valid file.
 */
std::optional<std::string> getExtension(const std::string& str_path) {
  fs::path p{ str_path };

  if (getPathType(p) == 'f') {
    return to_lowercase(p.extension().string());
  }

  return {};
}

/** 
 * This function retrieves the file extension of a regular file, if available, from a directory entry.
 * 
 * @param dir_entry The directory entry object representing the file.
 * @return The file extension in lowercase, or an empty optional if not a valid file.
 */
std::optional<std::string> getExtension(const std::filesystem::directory_entry& dir_entry) {
  fs::path p{ dir_entry.path() };

  if (getPathType(p) == 'f') {
    return to_lowercase(p.extension().string());
  }

  return {};
}
