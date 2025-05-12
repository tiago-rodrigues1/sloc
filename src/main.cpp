/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Add your name here
 * @date	September, 9th 2024.
 * @remark On 2022-09-9 changed ...
 */
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <dirent.h>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "file_utils.hpp"
#include "parser.hpp"
#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"
#include "validate.hpp"
#include "printer.hpp"


//== Main entry

int main(int argc, char* argv[]) {
  RunningOpt run_options;
  std::vector<FileInfo> db;
  Parser parser;
  Sum_total sum_total;

  validate_arguments(argc, argv, run_options);
  namespace fs = std::filesystem;

  for (const std::string& filePath : run_options.input_list) {
    FileInfo fi;

    fi.filename = filePath;
    fi.type = getLangType(fs::path(filePath).extension().string());

    std::ifstream ifs{ filePath };
    std::string line;

    if (ifs.is_open()) {
      while (std::getline(ifs, line)) {
        line = trim(line);
        fi.n_lines++;

        if (line.size() == 0) {
          fi.n_blank++;
          continue;
        }

        SlocCounter sc = parser.parse(line);

        fi.n_doc_comments += sc.n_doc_comments;
        fi.n_loc += sc.n_loc;
        fi.n_comments += sc.n_comments;
      }

      ifs.close();
    }

    db.push_back(fi);
  }

  sort_files(db, run_options);
  print_result(db, sum_total);

  return EXIT_SUCCESS;
}
