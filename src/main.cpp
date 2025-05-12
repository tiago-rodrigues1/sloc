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
  LineCounter sum_total;

  validate_arguments(argc, argv, run_options);

  for (const std::string& filePath : run_options.input_list) {
    FileInfo file;

    file.filename = filePath;
    file.type = getLangType( getExtension(filePath).value() );

    std::ifstream ifs{ filePath };
    std::string line;

    if (ifs.is_open()) {
      while (std::getline(ifs, line)) {
        file.n_lines++;

        line = trim(line);

        if (line.size() == 0) {
          file.n_blank++;
          continue;
        }

        LineCounter lc = parser.parse(line);

        file.n_doc_comments += lc.n_doc_comments;
        file.n_loc += lc.n_loc;
        file.n_comments += lc.n_comments;
      }

      ifs.close();
    }

    db.push_back(file);
  }

  sort_files(db, run_options);
  print_result(db, sum_total);

  return EXIT_SUCCESS;
}
