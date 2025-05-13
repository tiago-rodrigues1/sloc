#include <algorithm>
#include <iostream>

#include "sloc_definitions.hpp"
#include "sloc_utils.hpp"

/**
 * Based on the specified order option and the ascending flag, this function
 * compares fields like comment count, blank lines, LOC, filename, file type,
 * or documentation comments.
 *
 * @param order_option Character indicating the sorting criterion.
 * @param is_ascending True for ascending order, false for descending.
 * @param a First file info object.
 * @param b Second file info object.
 * @return True if 'a' should be ordered before 'b' based on the selected criteria and order
 direction; false otherwise.
 */
bool compare(const char& order_option,
             const bool& is_ascending,
             const FileInfo& a,
             const FileInfo& b) {
  switch (order_option) {
  case 'c':
    return is_ascending ? a.n_comments < b.n_comments : a.n_comments > b.n_comments;
  case 'b':
    return is_ascending ? a.n_blank < b.n_blank : a.n_blank > b.n_blank;
  case 'a':
    return is_ascending ? a.n_lines < b.n_lines : a.n_lines > b.n_lines;
  case 's':
    return is_ascending ? a.n_loc < b.n_loc : a.n_loc > b.n_loc;
  case 'f':
    return is_ascending ? a.filename[0] < b.filename[0]
                        : a.filename[0] > b.filename[0];  //? Garante ordem lexical ?
  case 't':
    return is_ascending ? a.type < b.type : a.type > b.type;
  case 'd':
    return is_ascending ? a.n_doc_comments < b.n_doc_comments : a.n_doc_comments > b.n_doc_comments;
  default:
    return false;
  }
}

/**
 * Applies the sorting configuration stored in run_options to sort
 * the provided list of FileInfo objects using the compare() function.
 *
 * @param file_infos Reference to the vector of FileInfo to sort.
 * @param run_options Structure containing the sorting option and a flag indicating whether the
 * order is ascending or descending.
 */
void sort_files(std::vector<FileInfo>& file_infos, RunningOpt& run_options) {

  if (run_options.order_option != (char)0) {
    std::sort(
      file_infos.begin(), file_infos.end(), [&run_options](const FileInfo& a, const FileInfo& b) {
        return compare(run_options.order_option, run_options.is_ascending, a, b);
      });
  }
}

/**
 * Displays syntax, available options, and examples of how to use the
 * SLOC counter via command-line interface.
 */
void usage() {
  std::cout
    << "Welcome to sloc cpp, version 1.0, (c) DIMAp/UFRN. \n"
       "NAME \n"
       "sloc - single line of code counter. \n"
       "\n"
       "SYNOPSIS\n"
       "sloc [-h | --help] [-r] [(-s | -S) f|t|c|b|s|a] <file | directory>\n"
       "\n"
       "EXAMPLES\n"
       "sloc main.cpp sloc.cpp\n"
       "Counts loc, comments, blanks of the source files 'main.cpp' and 'sloc.cpp'\n"
       "\n"
       "sloc source \n"
       "Counts loc, comments, blanks of all C/C++ source files inside 'source' \n"
       "\n"
       "sloc -r -s c source \n"
       "Counts loc, comments, blanks of all C/C++ source files recursively inside 'source' \n"
       "and sort the result in ascending order by # of comment lines.\n"
       "\n"
       "DESCRIPTION\n"
       "Sloc counts the individual number **lines of code** (LOC), comments, and blank\n"
       "lines found in a list of files or directories passed as the last argument\n"
       "(after options).\n"
       "After the counting process is concluded the program prints out to the standard\n"
       "output a table summarizing the information gathered, by each source file and/or\n"
       "directory provided.\n"
       "It is possible to inform which fields sloc should use to sort the data by, as\n"
       "well as if the data should be presented in ascending/descending numeric order.\n"
       "\n"
       "OPTIONS:\n"
       "-h/--help\n"
       "Display this information.\n"
       "\n"
       "-r\n"
       "Look for files recursively in the directory provided.\n"
       "\n"
       "-f\n"
       "Show full path of the files\n"
       "-s f|t|c|d|b|s|a\n"
       "Sort table in ASCENDING order by (f)ilename, (t) filetype,\n"
       "(c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll.\n"
       "Default is to show files in ordem of appearance.\n"
       "\n"
       "-S f|t|c|d|b|s|a\n"
       "Sort table in DESCENDING order by (f)ilename, (t) filetype,\n"
       "(c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll.\n"
       "Default is to show files in ordem of appearance.\n";
}

/**
 * Returns a new string with all characters in lowercase.
 *
 * @param str The input string.
 * @return The lowercase version of the input string.
 */
std::string to_lowercase(const std::string& str) {
  std::string result = str;
  std::transform(result.begin(), result.end(), result.begin(), ::tolower);

  return result;
}

/**
 * Trims characters from the beginning of a string.
 *
 * @param s The input string.
 * @param t A C-string containing the characters to trim.
 * @return A new string with leading characters removed.
 */

std::string ltrim(const std::string& s, const char* t) {
  std::string clone{ s };
  clone.erase(0, clone.find_first_not_of(t));
  return clone;
}

/**
 * Trims characters from the end of a string.
 *
 * @param s The input string.
 * @param t A C-string containing the characters to trim.
 * @return A new string with trailing characters removed.
 */
std::string rtrim(const std::string& s, const char* t) {
  std::string clone{ s };
  clone.erase(clone.find_last_not_of(t) + 1);
  return clone;
}

/**
 * Applies ltrim and rtrim in sequence.
 *
 * @param s The input string.
 * @param t A C-string containing the characters to trim.
 * @return A new string with leading and trailing characters removed.
 */
std::string trim(const std::string& s, const char* t) {
  std::string clone{ s };
  clone = ltrim(clone, t);
  clone = rtrim(clone, t);

  return clone;
}
