#ifndef SLOC_DEFINITIONS_HPP
#define SLOC_DEFINITIONS_HPP
#include <string>
#include <vector>

struct RunningOpt {
  std::vector<std::string> input_list;  //!< This might be a list of filenames or a directories.
  bool isRecursive{ false };
  bool isAscending{ false };
  char orderOption = (char)0;
};

enum lang_type_e : std::uint8_t {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};

/// Integer type for counting lines.
using count_t = unsigned long;

struct SlocCounter {
  count_t n_blank { 0 };         //!< # of blank lines in the file.
  count_t n_comments { 0 };      //!< # of comment lines.
  count_t n_loc { 0 };           //!< # lines of code.
  count_t n_lines { 0 };         //!< # of lines.
  count_t n_doc_comments { 0 };  //!< # of doc comment lines.
};

/// Stores the file information we are collecting.
class FileInfo {
public:
  std::string filename;    //!< the filename.
  lang_type_e type;        //!< the language type.
  count_t n_blank;         //!< # of blank lines in the file.
  count_t n_comments;      //!< # of comment lines.
  count_t n_loc;           //!< # lines of code.
  count_t n_lines;         //!< # of lines.
  count_t n_doc_comments;  //!< # of doc comment lines.

  /// Ctro.
  FileInfo(std::string fn = "",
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

struct Sum_total {
  size_t sum_comments = 0;
  size_t sum_doc_comments = 0;
  size_t sum_blank = 0;
  size_t sum_code = 0;
  size_t sum_lines = 0;
};

#endif