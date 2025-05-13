#ifndef SLOC_DEFINITIONS_HPP
#define SLOC_DEFINITIONS_HPP
#include <string>
#include <vector>

/**
 * @struct RunningOpt
 *
 * This structure stores user preferences, such as whether to process
 * directories recursively, the chosen sorting order, and whether to display
 * full paths in the output.
 */
struct RunningOpt {
  std::vector<std::string> input_list;  //!< List of input file or directory paths.
  bool is_recursive{ false };            //!< Flag to enable recursive directory traversal.
  bool is_ascending{ false };            //!< Flag to indicate ascending (true) or descending (false) sort.
  bool show_full_path{ false };         //!< Flag to show the full path of each file.
  char order_option = (char)0;           //!< Sorting criterion: one of 'f', 't', 'c', 'd', 'b', 's', or 'a'.
};

/**
 * @enum lang_type_e
 * Enumerates the supported source file types.
 */
enum lang_type_e : std::uint8_t {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};

/// Integer type for counting lines.
using count_t = unsigned long;

/**
 * @struct LineCounter
 *
 * Includes blank lines, comment lines, documentation comments, total lines, and lines of code (LOC).
 */
struct LineCounter {
  count_t n_blank { 0 };         //!< # of blank lines in the file.
  count_t n_comments { 0 };      //!< # of comment lines.
  count_t n_loc { 0 };           //!< # lines of code.
  count_t n_lines { 0 };         //!< # of lines.
  count_t n_doc_comments { 0 };  //!< # of doc comment lines.
};

/**
 * @class FileInfo
 *
 * Used to aggregate data about each file, including name, type, and line counts.
 */
class FileInfo {
public:
  std::string filename;    //!< the filename.
  lang_type_e type;        //!< the language type.
  count_t n_blank;         //!< # of blank lines in the file.
  count_t n_comments;      //!< # of comment lines.
  count_t n_loc;           //!< # lines of code.
  count_t n_lines;         //!< # of lines.
  count_t n_doc_comments;  //!< # of doc comment lines.

/**
   * Constructs a FileInfo object with optional initial values.
   * @param fn Filename.
   * @param t Language type.
   * @param nb Number of blank lines.
   * @param nc Number of comment lines.
   * @param nl Number of LOC.
   * @param ni Total number of lines.
   * @param nd Number of doc comment lines.
   */  FileInfo(std::string fn = "",
           lang_type_e t = UNDEF,
           count_t nb = 0,
           count_t nc = 0,
           count_t nl = 0,
           count_t ni = 0,
           count_t nd = 0)
      : filename{ std::move(fn) }, type{ t }, n_blank{ nb }, n_comments{ nc }, n_loc{ nl },
        n_lines{ ni }, n_doc_comments{ nd } {
    /* empty*/
  }
};

#endif