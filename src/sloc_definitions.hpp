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

#endif