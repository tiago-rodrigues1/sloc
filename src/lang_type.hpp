#ifndef LANG_TYPE_HPP
#define LANG_TYPE_HPP
#include <string>

enum lang_type_e : std::uint8_t {
    C = 0,  //!< C language
    CPP,    //!< C++ language
    H,      //!< C/C++ header
    HPP,    //!< C++ header
    UNDEF,  //!< Undefined type.
  };

#endif