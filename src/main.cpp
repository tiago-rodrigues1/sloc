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
#include <fstream>
#include <iomanip>

#include "file_utils.hpp"
#include "parser.hpp"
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
  std::vector<FileInfo> db;
  Parser parser;

  validate_arguments(argc, argv, run_options);

  for (const std::string& filePath : run_options.input_list) {
    FileInfo fi;

    fi.filename = filePath;
    fi.type = getLangType(filePath);

    std::ifstream ifs{ filePath };
    std::string line;

    if (ifs.is_open()) {
      while (std::getline(ifs, line)) {
        line = trim(line);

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
    std::cout << "Blank = " << fi.n_blank << '\n';
    std::cout << "DOCS = " << fi.n_doc_comments << '\n';
    std::cout << "LOC = " << fi.n_loc << '\n';
    std::cout << "COMMENTS = " << fi.n_comments << '\n';

  }

  return EXIT_SUCCESS;
}
