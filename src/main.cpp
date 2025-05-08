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
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "file_info.hpp"
#include "sloc_utils.hpp"
#include "sloc_definitions.hpp"
#include "validate.hpp"

void result_test(std::vector<FileInfo> file_infos) {
  for (size_t i = 0; i < file_infos.size(); ++i) {
    std::cout << file_infos[i].filename << "\n";
    std::cout << file_infos[i].type << "\n";
    std::cout << file_infos[i].n_comments << "\n";
    std::cout << file_infos[i].n_blank << "\n";
    std::cout << file_infos[i].n_loc << "\n";
    std::cout << file_infos[i].n_lines << "\n";
  }
}

void result() {
  std::cout << "Files processed: 3\n"
               "-----------------------------------------------------------------------------------"
               "-------------------------------\n"
               "Filename            Language      Comments        Doc Comments    Blank           "
               "Code            # of lines \n"
               "-----------------------------------------------------------------------------------"
               "-------------------------------\n"

               "-----------------------------------------------------------------------------------"
               "-------------------------------\n"

               "-----------------------------------------------------------------------------------"
               "-------------------------------\n";
}

//== Main entry

int main(int argc, char* argv[]) {
  RunningOpt run_options;

  validate_arguments(argc, argv, run_options);

  std::vector<FileInfo> db;

  FileInfo fc;
  fc.filename = "test.cpp";
  fc.type = CPP;
  fc.n_comments = 4;
  fc.n_blank = 5;
  fc.n_loc = 15;
  fc.n_lines = 20;

  db.push_back(fc);

  sort_files(db, run_options);
  result_test(db);

  // db.emplace_back("test.cpp", CPP, 3, 10, 15, 18);

  return EXIT_SUCCESS;
}
