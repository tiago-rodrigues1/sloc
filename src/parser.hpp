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
  sloc_states_e current_state;
public:
  Parser();
  bool check_for_comment(const std::string& line, LineCounter& lc);
  bool update_state(sloc_states_e newState);
  LineCounter parse(const std::string& line);
};

#endif