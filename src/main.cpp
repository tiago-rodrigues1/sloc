/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Luisa Ferreira
 * @author	Tiago Rodrigues
 * @date	May, 15th 2025.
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
#include "printer.hpp"
#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"
#include "validate.hpp"

/**
 * This function processes input C/C++ files, calculates the number of lines, comments, blank lines,
 * and doc comments, and then prints the results in a formatted table.
 * It handles command-line arguments to specify input files or directories.
 *
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return EXIT_SUCCESS if the program runs successfully.
 */
int main(int argc, char* argv[]) {
  RunningOpt run_options;    //!< Stores user-specified options for sorting and display.
  std::vector<FileInfo> db;  //!< Database of file information.
  Parser parser;             //!< Parser for processing each line of code.
  LineCounter sum_total;     //!< Keeps track of totals for all files.

  /// Validate and process command-line arguments.
  validate_arguments(argc, argv, run_options);

  /// Process each input file.
  for (const std::string& filePath : run_options.input_list) {
    FileInfo file;

    file.filename = filePath;                                 //!< Set the filename.
    file.type = getLangType(getExtension(filePath).value());  //!< Determine file's language type.

    std::ifstream ifs{ filePath };
    std::string line;

    /// Open the file and process each line.
    if (ifs.is_open()) {
      while (std::getline(ifs, line)) {
        file.n_lines++;

        line = trim(line);

        if (line.size() == 0) {
          file.n_blank++;
          continue;
        }

        /// Parse the line for comments and code.
        LineCounter lc = parser.parse(line);

        file.n_doc_comments += lc.n_doc_comments;
        file.n_loc += lc.n_loc;
        file.n_comments += lc.n_comments;
      }

      ifs.close();
    }

    db.push_back(file);
  }

  /// Sort the files based on user preferences.
  sort_files(db, run_options);

  /// Print the results.
  print_result(db, sum_total, run_options);

  return EXIT_SUCCESS;
}
