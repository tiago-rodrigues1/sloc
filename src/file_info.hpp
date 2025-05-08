
#ifndef FILE_INFO_HPP
#define FILE_INFO_HPP
#include <vector>
#include <string>



struct RunningOpt {
  std::vector<std::string> input_list;  //!< This might be a list of filenames or a directories.
  bool isRecursive{ false };
  bool isAscending{ false };
  char orderOption = (char)0;
};

/// This enumeration lists all the supported languages.
enum lang_type_e : std::uint8_t {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};

//== Class/Struct declaration

/// Integer type for counting lines.
using count_t = unsigned long;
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
#endif