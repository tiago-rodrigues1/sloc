#ifndef PARSER_HPP
#define PARSER_HPP

#include <cstdint>
#include <string>

#include "sloc_definitions.hpp"

enum sloc_states_e : std::uint8_t {
  NEUTRAL = 0,
  COMMENT_BLOCK,
  DOC_BLOCK,
  LITERAL,
  SINGLE_LINE_CODE,
  SINGLE_LINE_COMMENT,
  SINGLE_LINE_DOC
};

class Parser {
private:
  sloc_states_e currentState;
  // void count(SlocCounter& sc);
public:
  Parser();
  bool checks(const std::string& line, SlocCounter& sc);
  bool updateState(sloc_states_e newState);
  SlocCounter parse(const std::string& line);
  // bool triggerUpdateState(const std::string& str);
};

#endif