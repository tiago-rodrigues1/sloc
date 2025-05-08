#include <algorithm>
#include <filesystem>
#include <iostream>
#include <vector>
#include <unordered_map>

#include "file_utils.hpp"
#include "sloc_utils.hpp"
#include "sloc_definitions.hpp"

namespace fs = std::filesystem;

lang_type_e getLangType(const std::string& extension) {
  std::unordered_map<std::string, lang_type_e> supportedLangs{ { ".c", lang_type_e::C },
                                                               { ".cpp", lang_type_e::CPP },
                                                               { ".h", lang_type_e::H },
                                                               { ".hpp", lang_type_e::HPP } };

  if (supportedLangs.count(extension) > 0) {
    return supportedLangs[extension];
  }

  return lang_type_e::UNDEF;
}

template <class DirIterator>
void iterateDir(DirIterator it, std::vector<std::string>& input_list, int* counterFile) {
  for (fs::directory_entry const& dir_entry : it) {
    if (!dir_entry.is_regular_file()) {
      continue;
    }

    std::optional<std::string> extension{ getExtension(dir_entry) };
    if (extension.has_value() and getLangType(extension.value()) != lang_type_e::UNDEF) {
      input_list.push_back(dir_entry.path().string());
      *counterFile += 1;
    }
  }
}

int createFileList(const std::string& strPath, bool recursive, std::vector<std::string>& input_list) {
  fs::path p { strPath };
  int counterFile { 0 };

  if (recursive) {
    iterateDir(fs::recursive_directory_iterator(p), input_list, &counterFile);
  } else {
    iterateDir(fs::directory_iterator(p), input_list, &counterFile);
  }

  return counterFile;
}

char getPathType(const std::string& strPath) {
  fs::path p{ strPath };
  fs::file_type fileType{ fs::status(p).type() };

  if (fileType == fs::file_type::directory) {
    return 'd';
  } else if (fileType == fs::file_type::regular) {
    return 'f';
  }
  
  return ' ';
}

std::optional<std::string> getExtension(const std::string& strPath) {
  fs::path p { strPath };

  if (getPathType(p) == 'f') {
    return to_lowercase(p.extension().string());
  }

  return {};
}

std::optional<std::string> getExtension(const std::filesystem::directory_entry& dirEntry) {
  fs::path p { dirEntry.path() };

  if (getPathType(p) == 'f') {
    return to_lowercase(p.extension().string());
  }

  return {};
}
